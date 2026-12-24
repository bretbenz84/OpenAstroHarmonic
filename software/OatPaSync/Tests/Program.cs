using System.Reflection;
using System.ComponentModel.Composition;
using System.ComponentModel.Composition.Hosting;
using System.Diagnostics;
using System.IO;
using System.Xml.Linq;
using NINA.Core.Model;
using NINA.Plugin.Interfaces;
using NINA.Plugins.PolarAlignment;
using NINA.Plugins.PolarAlignment.Bridge;
using OatPaSync;
using System.Collections.Concurrent;
using System.Runtime.Loader;

class Program {
    static async Task Main() {
        AssemblyLoadContext.Default.Resolving+=(ctx,id)=>{
            var p=Path.Combine(@"C:\Program Files\N.I.N.A. - Nighttime Imaging 'N' Astronomy",id.Name+".dll");
            return File.Exists(p)?ctx.LoadFromAssemblyPath(p):null;
        };
        await Execute();
    }
    static void Check(bool ok,string message) {
        if(!ok)throw new Exception(message);
        Console.WriteLine("PASS "+message);
    }
    static async Task Execute() {
        if(Environment.GetEnvironmentVariable("OAT_VERIFY")=="1") {
            Alpaca.CheckSettings(XDocument.Load(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),"OpenAstroTracker","OATControl.Settings")));
            var settings=XDocument.Load(Environment.GetEnvironmentVariable("OAT_USER_CONFIG")).Descendants("NINA.Plugins.PolarAlignment.Properties.Settings").Single().Elements("setting").ToDictionary(e=>e.Attribute("name").Value,e=>e.Value.Trim());
            Check(settings["SelectedPolarAlignmentSystem"]=="External" && Guid.Parse(settings["SelectedBridgeControllerId"])==Guid.Parse(typeof(Plugin).Assembly.GetCustomAttribute<System.Runtime.InteropServices.GuidAttribute>().Value) && settings["AutoPause"]=="False" && settings["AlignmentTolerance"]=="0.5","saved controller ID, tolerance, old controller disabled");
        }
        Check(Alpaca.Parse("Tracking,--Tza-,1,2,3,4,5") && Alpaca.Parse("Tracking,--T-a-,1,2,3,4,5") &&
              !Alpaca.Parse("Tracking,--T---,1,2,3,4,5"),"motor flags");
        try { Alpaca.Parse("bad");throw new Exception(); } catch(IOException){Console.WriteLine("PASS malformed status");}
        try { Alpaca.CheckSettings(XDocument.Parse("<Settings><Setting Key='MonitorNinaPA' Value='True'/></Settings>"));throw new Exception(); }
        catch(InvalidOperationException){Console.WriteLine("PASS dual controller interlock");}
        try { new Settings().Plan(241,0);throw new Exception(); } catch(IOException){Console.WriteLine("PASS travel limit");}
        typeof(PolarAlignmentPlugin).GetProperty("PluginId").SetValue(null,"1de8d7d3-f11e-494c-a371-95cb48dffa18");
        var b=new Bus(); var m=new Fake();
        m.initialSlew=true;
        using var catalog=new AssemblyCatalog(typeof(Plugin).Assembly);
        using var container=new CompositionContainer(catalog);
        container.ComposeExportedValue<IMessageBroker>(b);
        Check(container.GetExportedValue<IPluginManifest>() is Plugin,"MEF composition");
        var plugin=new Plugin(b,m,Console.WriteLine);
        Check(plugin.Name==Plugin.Label && plugin.MinimumApplicationVersion!=null,"NINA manifest");
        using var hub=BridgeHub.EnsureInitialized(b);
        await plugin.Initialize();
        try {
            await Task.Delay(650);
            Check(hub.IsControllerPresent,"actual TPPA registration");
            using var cts=new CancellationTokenSource(TimeSpan.FromSeconds(18));
            using var run=new BridgeControllerRun(b,cts);
            hub.AttachSession(run,Guid.Parse(plugin.Identifier));
            await run.OpenAsync(.5,false,cts.Token);
            try { using var blocked=File.Open(Plugin.GatePath,FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None);throw new Exception("Unprotected PA"); }
            catch(IOException) {Console.WriteLine("PASS alignment holds exclusive motion lock");}
            Check(await run.WaitForHardwareReadyAsync(TimeSpan.FromSeconds(4),cts.Token) && !m.initialSlew && !m.slowRead && m.commands.Count==0,"initial slew and HTTP timeout recover without motor commands");
            Task<BridgeControllerAsk> Sample(double error,bool finish=false,string status="Valid") =>
                run.PublishMeasurementAndWaitAsync(new BridgeMeasurementPayload {
                    MeasurementId=Guid.NewGuid().ToString("N"),Status=status,Northern=true,
                    AltitudeErrorArcMin=-1, AzimuthErrorArcMin=error,TotalErrorArcMin=error,
                    ToleranceArcMin=.5,AutoFinishConditionMet=finish,TimestampUtc=DateTimeOffset.UtcNow
                },cts.Token);
            await Sample(10,false,"Unstable");
            Check(m.commands.Count==0,"unstable solution skipped");
            var sw=Stopwatch.StartNew();
            var answer=await Sample(40);
            Check(answer.Kind==BridgeControllerAskKind.AdjustmentFinished && sw.ElapsedMilliseconds>=2200 &&
                m.commands.SequenceEqual(new[]{":MAL0.5500#",":MAZ-15.0000#"}) && b.keep>0,"bounded correction, duplicate grant ignored, settle after motion");
            await Sample(.3);
            Check((await Sample(.3,true)).Kind==BridgeControllerAskKind.VerificationRequested && m.commands.Count==2,"confirmed tolerance");
            m.fail=true;
            try { await Sample(3); } catch(Exception) {}
            await Task.Delay(300);
            Check(m.commands.Last()==":Q#" && run.HasControllerFault,"lost motor feedback stops run");
            hub.DetachSession(run);
            await Task.Delay(200);
            m.fail=false; m.Reset();
            using var stopSource=new CancellationTokenSource(TimeSpan.FromSeconds(12));
            using var second=new BridgeControllerRun(b,stopSource);
            hub.AttachSession(second,Guid.Parse(plugin.Identifier));
            await second.OpenAsync(.5,false,stopSource.Token);
            Check(await second.WaitForHardwareReadyAsync(TimeSpan.FromSeconds(3),stopSource.Token),"new session after fault");
            var response=second.PublishMeasurementAndWaitAsync(new BridgeMeasurementPayload{
                MeasurementId=Guid.NewGuid().ToString("N"),Status="Valid",Northern=true,AltitudeErrorArcMin=1,
                AzimuthErrorArcMin=-3,TotalErrorArcMin=3.16,ToleranceArcMin=.5,TimestampUtc=DateTimeOffset.UtcNow
            },stopSource.Token);
            await Task.Delay(150);
            sw.Restart();
            var stopped=await second.RequestStopAsync("UserStop",CancellationToken.None);
            Check(sw.ElapsedMilliseconds<3000 && stopped=="unknown","prompt stop acknowledgement without claiming verified hardware stop");
            await Task.Delay(300);
            Check(m.commands.Count==3 && m.commands.Last()==":Q#" && !response.IsCompletedSuccessfully,"operator cancellation stops movement without new exposure");
            hub.DetachSession(second);
        } finally { await plugin.Teardown(); }
        using var unlocked=File.Open(Plugin.GatePath,FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None);
        Console.WriteLine("PASS motion lock released after teardown");
        Check(m.commands.Count(s=>s==":Q#")==1,"single emergency stop across teardown");
    }
}
class Bus:IMessageBroker {
    readonly NINA.Plugin.Messaging.MessageBroker real=new();
    public int keep;
    public void Subscribe(string t,ISubscriber s)=>real.Subscribe(t,s);
    public void Unsubscribe(string t,ISubscriber s)=>real.Unsubscribe(t,s);
    public async Task Publish(IMessage msg) {
        {
            var e=BridgeEnvelope.FromJson((string)msg.Content);
            if(e.Kind=="KeepAlive")keep++;
            await real.Publish(msg);
            if(e.Kind=="AdjustmentGranted")await real.Publish(msg);
        }
    }
}
class Fake:IMount {
    public List<string> commands=new();
    public bool fail;
    int busy;
    public void Reset(){commands.Clear();busy=0;}
    public bool initialSlew;
    public bool slowRead=true;
    public Task Check(CancellationToken token) {
        if(initialSlew){initialSlew=false;throw new IOException("mock initial slew");}
        if(slowRead){slowRead=false;throw new TaskCanceledException("mock ASCOM description timeout",new TimeoutException());}
        return Task.CompletedTask;
    }
    public Task Command(string command,CancellationToken token) {
        commands.Add(command);busy=2;return Task.CompletedTask;
    }
    public Task<bool> Moving(CancellationToken token) {
        if(fail && busy>0)throw new IOException("test outage");
        return Task.FromResult(busy-->0);
    }
}
