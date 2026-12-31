class PackageTool {
    sealed class Board : ILink {
        internal bool commit,accepted,fast,slow;
        internal int rate=19200;
        public void Speed(int baud){rate=baud;}
        internal int writes;
        internal string fault="";
        readonly MemoryStream body=new MemoryStream();
        readonly byte[] package;
        int size;
        string id;
        public Board(byte[] pkg){package=pkg;id=Package.Verify(pkg);}
        public void BootWait() {Package.Check(commit,"unexpected boot");}
        public string Ask(string msg){
            if(msg==":XU2#") { Package.Check(fast && rate==19200,"bad switch");return "SWITCH460800"; }
            if(msg=="!FAST\n"){Package.Check(rate==460800,"wrong speed");return fault=="speed"?"ERR":"HEADER";}
            if(msg==":GVP#")return fault=="identity"?"Other":"OpenAstroTracker";
            if(msg==":GX#")return fault=="moving"?"Parked,---Z--,":"Parked,------,";
            if(msg==":XUI#")return fault=="legacy"?"0":Package.Target+","+
                (commit && fault!="slot"?"app1":"app0")+","+(commit&&!accepted?"T":"V")+","+
                (commit && fault=="build"?new string('0',64):id)+(fast?",F460800":"");
            if(msg==":GVN#")return "V1.13.17";
            if(msg==":XGM#")return fault=="config"?"":"ESP32,NEMA";
            if(msg==":XUC#"){accepted=true;return "ACCEPTED";}
            if(msg==(Package.Display(package)?":XUD#":":XU1#"))return "HEADER";
            if(msg=="!COMMIT\n"){
                Package.Check(rate==19200,"fast commit");
                Package.Check(body.ToArray().SequenceEqual(package.Skip(108)),"image reassembly");
                if(Package.Display(package)){
                    accepted=fault!="boot";return accepted?"DISPLAY,"+Package.Crc(body.ToArray()):"ERR,DIAL_BOOT";
                }
                commit=true;return "REBOOT";
            }
            Package.Check(msg.StartsWith("!")&&msg.EndsWith("\n")&&!msg.Contains(":")&&!msg.Contains("#")&&msg.Length<270,"bad framing");
            Package.Check(rate==(fast && !slow && !Package.Display(package)?460800:19200),"frame rate");
            var b=Convert.FromBase64String(msg.Substring(1));
            if(size==0){
                Package.Check(b.SequenceEqual(package.Take(108)),"bad header");size=BitConverter.ToInt32(b,8);
                return fault=="header"?"ERR,SIGNATURE":"NEXT,0";
            }
            int pos=(int)body.Length;
            Package.Check(pos==BitConverter.ToInt32(b,0)&&b.Length==4+Math.Min(192,size-pos),"bad offset");
            writes++;body.Write(b,4,b.Length-4);
            if(fault=="interrupt"&&writes==12)throw new TimeoutException();
            if(fault=="offset"&&writes==5)return "NEXT,0";
            if(body.Length==size)return fault=="hash"?"ERR,IMAGE":"VERIFIED";
            return "NEXT,"+body.Length;
        }
    }
    static void Tests(byte[] pkg) {
        foreach(int i in new[]{1,8,13,44,99,108,4096,pkg.Length-1}){
            byte[] bad=(byte[])pkg.Clone();bad[i]^=1;
            try{Package.Verify(bad);}catch(InvalidDataException){continue;}
            throw new Exception("Package damage accepted");
        }
        Console.WriteLine("PASS altered headers, signatures, and image bytes rejected");
        bool dial=Package.Display(pkg);
        if(!dial){
            var fallback=new Board(pkg){fast=true,slow=true};
            Update.Run(fallback,pkg,(n,msg)=>{},true);
            Package.Check(fallback.accepted && fallback.rate==19200,"forced slow");
            var mismatch=new Board(pkg){fast=true,fault="speed"};
            bool refused=false;
            try{Update.Run(mismatch,pkg,(n,msg)=>{});}catch(InvalidDataException){refused=true;}
            Package.Check(refused && mismatch.rate==19200 && mismatch.writes==0,"failed negotiation");
            Console.WriteLine("PASS forced slow and failed negotiation fallback");
        }
        foreach(bool fast in new[]{false,true})
        foreach(var fault in dial?new[]{"identity","legacy","moving","header","interrupt","offset","hash","boot",""}:new[]{"identity","legacy","moving","header","interrupt","offset","hash","slot","build","config",""}){
            var b=new Board(pkg){fault=fault,fast=fast};bool success=false;
            try{Update.Run(b,pkg,(n,s)=>{});success=true;}
            catch(Exception e)when(e is InvalidDataException || e is TimeoutException){}
            bool trial=fault=="slot"||fault=="build"||fault=="config";
            Package.Check(b.rate==19200,"normal speed recovery");
            Package.Check(success==(fault=="") && b.accepted==success && b.commit==(!dial && (success||trial)),"state: "+fault);
            Console.WriteLine("PASS "+(fast?"new ":"legacy ")+(success?"whole transfer and trial acceptance":fault)+" ("+b.writes+" data frames)");
        }
    }
    static int Main(string[] args){
        try {
            bool named=args.Length==2 && args[0]=="display" && (args[1]=="left" || args[1]=="right");
            if(!named && (args.Length!=1 || (args[0]!="build" && args[0]!="test" && args[0]!="display")))
                throw new Exception("Use build, display [left|right] or test");
            var dir=AppDomain.CurrentDomain.BaseDirectory;
            if(args[0]=="display"){
                var env=named ? "remote_"+args[1] : "remote";
                var output=named ? "XIAO-Level-"+args[1]+".oae" : "XIAO-Level.oae";
                var image=Path.Combine(dir,@"..\xiao\.pio\build",env,"firmware.bin");
                var pkg=Package.Sign(File.ReadAllBytes(image),true);
                Console.WriteLine("Display SHA256 "+Package.Verify(pkg));
                Tests(pkg);
                File.WriteAllBytes(Path.Combine(dir,output),pkg);
                Console.WriteLine("Packaged "+env+" as "+output);
                return 0;
            }
            var file=Path.Combine(dir,"OAE-V1.oae");
            byte[] data=args[0]=="build"?Package.Sign(File.ReadAllBytes(Path.Combine(dir,@"..\esp32\.pio\build\paired\firmware.bin"))):File.ReadAllBytes(file);
            Console.WriteLine("Build ID "+Package.Verify(data));
            Tests(data);
            if(args[0]=="build")File.WriteAllBytes(file,data);
            return 0;
        } catch(Exception e){Console.Error.WriteLine(e);return 1;}
    }
}
