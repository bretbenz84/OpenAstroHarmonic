using System.ComponentModel.Composition;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Runtime.CompilerServices;
using System.Threading.Channels;
using Newtonsoft.Json;
using Newtonsoft.Json.Linq;
using NINA.Core.Model;
using NINA.Core.Utility;
using NINA.Plugin;
using NINA.Plugin.Interfaces;

[assembly: Guid("07b763e7-35f6-48c5-b14a-c441b75e8964")]
[assembly: AssemblyMetadata("MinimumApplicationVersion","3.2.0.9001")]
[assembly: AssemblyMetadata("Tags","Polar Alignment,OpenAstroTracker")]
[assembly: InternalsVisibleTo("Tests")]
namespace OatPaSync;

internal sealed class Outgoing(string json) : IMessage {
    public Guid SenderId => new("07b763e7-35f6-48c5-b14a-c441b75e8964");
    public string Sender => Plugin.Label;
    public DateTimeOffset SentAt {get;}=DateTimeOffset.UtcNow;
    public Guid MessageId {get;}=Guid.NewGuid();
    public DateTimeOffset? Expiration=>null;
    public Guid? CorrelationId=>null;
    public int Version=>1;
    public IDictionary<string,object> CustomHeaders {get;}=new Dictionary<string,object>();
    public string Topic=>"PolarAlignmentPlugin_PolarAlignment_ExternalCommand";
    public object Content=>json;
}

[Export(typeof(IPluginManifest))]
public sealed class Plugin : PluginBase, ISubscriber {
    internal const string Label="OAT PA Sync";
    const string Events="PolarAlignmentPlugin_PolarAlignment_ExternalEvent";
    readonly IMessageBroker broker;
    readonly IMount mount;
    readonly Channel<JObject> queue=Channel.CreateUnbounded<JObject>();
    readonly CancellationTokenSource lifetime=new();
    readonly HashSet<string> sessions=new(), measurements=new();
    readonly Action<string> log;
    Task? worker,beacon;
    long sequence,lastContact;
    volatile string? session;
    volatile bool stopping;
    volatile CancellationTokenSource? operation;
    string? pending,window;
    double alt,az,previous;
    bool moving,paused,faulted,stopSent;
    long requestTime;
    int corrections,worse;
    Settings options=new();

    [ImportingConstructor]
    public Plugin(IMessageBroker messageBroker):this(messageBroker,new Alpaca(),s=>Logger.Info("[OAT PA Sync] "+s)) {}
    internal Plugin(IMessageBroker b, IMount m, Action<string> logger) { broker=b;mount=m;log=logger; }
    public override Task Initialize() {
        broker.Subscribe(Events,this);
        worker=Task.Run(Process);
        beacon=Task.Run(Announce);
        return Task.CompletedTask;
    }
    public override async Task Teardown() {
        broker.Unsubscribe(Events,this);
        lifetime.Cancel();
        operation?.Cancel();
        queue.Writer.TryComplete();
        if(worker!=null) await worker;
        Release(null);
        if(beacon!=null) await beacon;
    }
    Task Send(string kind,object payload,bool announce=false) {
        string data=JsonConvert.SerializeObject(new {Version=1,SessionId=announce?null:session,
            CommandId=Guid.NewGuid().ToString("N"),SequenceNumber=Interlocked.Increment(ref sequence),
            Kind=kind,IntendedRecipient="TPPA",Payload=payload});
        return broker.Publish(new Outgoing(data));
    }
    async Task Announce() {
        using var timer=new PeriodicTimer(TimeSpan.FromSeconds(2));
        try {
            do {
                try {
                    await Send("Capabilities",new {Controller=Label,ControllerVersion="1.0.2",InterfaceVersion=1,
                        SupportedKinds=new[]{"ControllerReady","BeginAdjustment","RequestMeasurement","RequestCompletion","KeepAlive","Stopped","Fault"}},true);
                } catch(Exception ex) {log(ex.Message);}
            } while(await timer.WaitForNextTickAsync(lifetime.Token));
        } catch(OperationCanceledException) {}
    }
    public Task OnMessageReceived(IMessage msg) {
        if(msg.Topic!=Events || msg.SenderId!=new Guid("1de8d7d3-f11e-494c-a371-95cb48dffa18") || msg.Content is not string json)
            return Task.CompletedTask;
        try { Accept(JObject.Parse(json)); } catch(Exception ex) {log(ex.Message);}
        return Task.CompletedTask;
    }
    // Windows releases the exclusive handle on exit, including abnormal exits.
    internal static readonly string GatePath=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile),
        "Documents","TelescopeStartup","motion.lock");
    readonly object gateSync=new();
    FileStream? gateFile;
    string? gateOwner;
    void Reserve(string id) {
        lock(gateSync) {
            if(gateOwner!=null)return;
            try {
                gateFile=new FileStream(GatePath,FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None);
                gateOwner=id;
            } catch(Exception ex) { log("Cannot reserve motion: "+ex.Message); }
        }
    }
    void Release(string? id) {
        lock(gateSync) {
            if(id!=null && id!=gateOwner)return;
            gateFile?.Dispose();gateFile=null;gateOwner=null;
        }
    }
    internal void Accept(JObject e) {
        if((int?)e["Version"]!=1 || (string?)e["IntendedRecipient"]!=Label ||
           e["Payload"] is not JObject p || (string?)e["SessionId"] is not {Length:>0} id) return;
        string? kind=(string?)e["Kind"];
        if(kind=="Capabilities" || lifetime.IsCancellationRequested)return;
        if(kind=="SessionState" && (string?)p["State"]=="Preparing" && session==null) {
            // Lock before returning control to TPPA for its initial reference slew.
            Reserve(id);
        }
        if(id==session) {
            Interlocked.Exchange(ref lastContact,Environment.TickCount64);
            if(kind is "StopRequested" or "SessionEnded")stopping=true;
            if(kind is "StopRequested" or "SessionEnded" || (kind=="PauseRequested" && (bool?)p["Paused"]==true))
                operation?.Cancel();
        }
        queue.Writer.TryWrite(e);
    }
    async Task Process() {
        await foreach(var e in queue.Reader.ReadAllAsync()) {
            try {
                if(lifetime.IsCancellationRequested) break;
                await Handle((string)e["SessionId"]!, (string)e["Kind"]!, (JObject)e["Payload"]!);
            } catch(Exception ex) {
                pending=null;
                if(moving) await Abort();
                if(lifetime.IsCancellationRequested) break;
                if(stopping || (operation?.IsCancellationRequested==true && ex is OperationCanceledException && !faulted))continue;
                faulted=true;
                log("Stopped: "+ex.Message);
                try { await Send("Fault",new {Reason="ControllerFault",Detail=ex.Message,HardwareStopStatus=moving?"unknown":"ok"}); }
                catch(Exception err){log(err.Message);}
            }
        }
        if(moving)await Abort();
    }
    async Task Abort() {
        faulted=true;
        if(stopSent)return;
        stopSent=true;
        try {
            await mount.Command(":Q#",CancellationToken.None);
            log("Emergency stop sent. Check tracking before restarting.");
        } catch(Exception ex){log("Cannot confirm motor stop: "+ex.Message);}
    }
    Task Ready()=>Send("ControllerReady",new {Controller=Label,HardwareConnected=true,HardwareReady=true,LinkPath="Local Alpaca"});
    Task Next(string reason)=>Send("RequestMeasurement",new {WindowId=window,StationaryAndSettled=true,SettleSeconds=0,Reason=reason});
    async Task Preflight(CancellationToken ct) {
        await mount.Check(ct);
        if(await mount.Moving(ct))throw new IOException("ALT/AZ still moving.");
        ct.ThrowIfCancellationRequested();
    }
    // TPPA opens its session just before starting the initial RA/Dec slew.
    // Retry read-only checks while it slews. Never retry a motor command.
    async Task WaitForReference(CancellationToken token) {
        long until=Environment.TickCount64+120000;
        while(true) {
            token.ThrowIfCancellationRequested();
            try {
                await Preflight(token);
                return;
            } catch(Exception e) when(!token.IsCancellationRequested && Environment.TickCount64<until &&
                (e is IOException || e is OperationCanceledException { InnerException: TimeoutException })) {
                log("Waiting for initial slew / tracking: "+e.Message);
                await Task.Delay(800,token);
            }
        }
    }
    async Task Handle(string id,string kind,JObject p) {
        if(kind=="SessionState" && (string?)p["State"]=="Preparing" && session==null && sessions.Add(id)) {
            session=id;
            operation=CancellationTokenSource.CreateLinkedTokenSource(lifetime.Token);
            Interlocked.Exchange(ref lastContact,Environment.TickCount64);
            faulted=paused=moving=stopSent=stopping=false;
            pending=window=null; measurements.Clear(); previous=0; worse=corrections=0;
            if(gateOwner!=id)throw new IOException("Motion lock unavailable. Check for a Stellarium slew.");
            options=Settings.Load();
            await WaitForReference(operation.Token);
            log("Ready "+id);
            await Ready(); return;
        }
        if(session!=id)return;
        if(stopping && kind is not ("SessionEnded" or "StopRequested"))return;
        if(kind=="SessionEnded") {
            log("End "+p["Reason"]);operation?.Cancel();Release(id);session=null;return;
        }
        if(kind=="StopRequested") {
            stopping=true;
            paused=true;pending=null;
            await Send("Stopped",new {Reason=(string?)p["Reason"],HardwareStopStatus=moving?"unknown":"ok"});
            return;
        }
        if(faulted)return;
        if(kind=="PauseRequested") {
            paused=(bool?)p["Paused"]!=false;
            pending=null;
            if(!paused) {
                operation=CancellationTokenSource.CreateLinkedTokenSource(lifetime.Token);
                await Preflight(operation.Token); await Ready();
            } else await Next("Paused");
            return;
        }
        if(paused || operation!.IsCancellationRequested)return;
        if(kind=="Measurement") {
            string mid=(string?)p["MeasurementId"]??throw new IOException("Missing measurement identity");
            if(!measurements.Add(mid))return;
            if(pending!=null || (string?)p["SessionId"]!=id)throw new IOException("Unexpected measurement");
            window=null;
            if((string?)p["Status"]!="Valid") {await Next("VerifyOnly");return;}
            var total=Number(p,"TotalErrorArcMin");
            var tolerance=Number(p,"ToleranceArcMin");
            if(tolerance<=0 || total<0 || (bool?)p["Northern"]!=true)throw new IOException("Check northern hemisphere and tolerance");
            log($"Sample {mid}: {total:F3} arcmin, tolerance {tolerance:F3}");
            if(total<=tolerance) {
                if((bool?)p["AutoFinishConditionMet"]==true)await Send("RequestCompletion",new {Reason="CompletionRequested"});
                else await Next("VerifyOnly");
                return;
            }
            if(++corrections>options.MaxCorrections)throw new IOException("Correction limit");
            worse=previous>0 && total>previous*1.1?worse+1:0;
            if(worse>=2)throw new IOException("Diverging corrections. Check axis calibration and polarity.");
            previous=total;
            (alt,az)=options.Plan(Number(p,"AltitudeErrorArcMin"),Number(p,"AzimuthErrorArcMin"));
            pending=mid;
            requestTime=Environment.TickCount64;
            await Send("BeginAdjustment",new {MeasurementId=mid,PlannedAltitudeArcMin=alt,PlannedAzimuthArcMin=az});
        } else if(kind=="AdjustmentGranted" && pending!=null && pending==(string?)p["MeasurementId"]) {
            pending=null;
            if(Environment.TickCount64-requestTime>5000)throw new IOException("Expired grant");
            window=(string?)p["WindowId"];
            if(string.IsNullOrWhiteSpace(window) || (long?)p["MaxWindowMs"] is not > 6000)throw new IOException("Invalid adjustment grant");
            using var bound=CancellationTokenSource.CreateLinkedTokenSource(operation.Token);
            bound.CancelAfter(TimeSpan.FromMilliseconds(Math.Min(90000,(long)p["MaxWindowMs"]!-3000)));
            await Move(bound.Token);
            await Next("StepFinished");
        }
    }
    static double Number(JObject p,string key) => (double?)p[key] is double d && double.IsFinite(d)?d:throw new IOException("Bad "+key);
    async Task Move(CancellationToken ct) {
        await Preflight(ct);
        if(Environment.TickCount64-requestTime>7000)throw new IOException("Stale correction");
        log($"Window {window}: ALT {alt:F4}, AZ {az:F4} arcmin");
        moving=true;
        if(alt!=0)await mount.Command(FormattableString.Invariant($":MAL{alt:F4}#"),ct);
        ct.ThrowIfCancellationRequested();
        if(az!=0)await mount.Command(FormattableString.Invariant($":MAZ{az:F4}#"),ct);
        long still=0,keep=0;
        bool observed=false;
        while(true) {
            await Task.Delay(250,ct);
            bool busy=await mount.Moving(ct);
            long now=Environment.TickCount64;
            if(now-Interlocked.Read(ref lastContact)>8000)throw new IOException("TPPA heartbeat lost");
            if(now-keep>=1500) {
                await Send("KeepAlive",new {WindowId=window,State=busy?"Moving":"Settling"});
                keep=now;
            }
            if(busy){still=0;observed=true;}
            else if(still==0)still=now;
            else if(now-still>=options.SettleSeconds*1000)break;
        }
        ct.ThrowIfCancellationRequested();
        if(!observed && Math.Max(Math.Abs(alt),Math.Abs(az))>=4)
            throw new IOException("Expected ALT/AZ motion was not observed.");
        moving=false;
        log("Stationary and settled; requesting exposure");
    }
}

internal sealed class Settings {
    public double AltGain {get;set;}=0.55;
    public double AzGain {get;set;}=0.55;
    public double SettleSeconds {get;set;}=1.5;
    public double MaxStepArcMin {get;set;}=15;
    public int MaxCorrections {get;set;}=20;
    internal static Settings Load() {
        var file=Path.Combine(Path.GetDirectoryName(typeof(Settings).Assembly.Location)!,"OatPaSync.json");
        var s=File.Exists(file)?JsonConvert.DeserializeObject<Settings>(File.ReadAllText(file))!:new Settings();
        if(!(s.AltGain is >0 and <=1 && s.AzGain is >0 and <=1 && s.SettleSeconds is >=0.5 and <=15 &&
            s.MaxStepArcMin is >=1 and <=60 && s.MaxCorrections is >=1 and <=50))throw new IOException("Invalid OAT PA Sync settings");
        return s;
    }
    internal (double,double) Plan(double a,double z) {
        if(!double.IsFinite(a+z) || Math.Max(Math.Abs(a),Math.Abs(z))>240)throw new IOException("Outside 4 degree correction limit");
        double Step(double v)=>Math.Round(Math.Clamp(-v,-MaxStepArcMin,MaxStepArcMin),4);
        var result=(Step(a*AltGain),Step(z*AzGain));
        if(result==(0d,0d))throw new IOException("Empty correction");
        return result;
    }
}
