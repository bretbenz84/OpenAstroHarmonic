global using System;
global using System.IO;
global using System.IO.Ports;
global using System.Linq;
global using System.Diagnostics;
global using System.Security.Cryptography;
global using System.Text;
global using System.Threading;
global using System.Drawing;
global using System.Windows.Forms;
global using System.Net;
global using System.Web.Script.Serialization;
global using System.Collections.Generic;
global using System.Threading.Tasks;

static class Package {
    const string KeyName=LocalBoard.KeyName;
    const string Pub=LocalBoard.Pub;
    internal const string Target=LocalBoard.Target;
    internal static string Hex(byte[] b) => BitConverter.ToString(b).Replace("-","");
    static byte[] Hash(byte[] b) { using(var h=SHA256.Create())return h.ComputeHash(b); }
    internal static void Check(bool ok,string reason){ if(!ok) throw new InvalidDataException(reason); }
    static void Image(byte[] b) {
        Check(b.Length>=65536 && b.Length<=0x140000 && b.Length%16==0 && b[0]==0xe9 &&
            b[12]==0 && b[13]==0 && b[23]==1 && BitConverter.ToUInt32(b,32)==0xabcd5432 &&
            Encoding.ASCII.GetString(b).Contains(Target) &&
            Hash(b.Take(b.Length-32).ToArray()).SequenceEqual(b.Skip(b.Length-32)),
            "Expected an intact ESP32 application built for this mount with serial updates enabled.");
    }
    internal static bool Display(byte[] pkg) => pkg.Length>=8 && Encoding.ASCII.GetString(pkg,0,8)=="XIAOI2C1";
    static void DialImage(byte[] b) {
        Check(b.Length>=4096 && b.Length<=0x1ff00 && BitConverter.ToUInt32(b,0)==0x20008000 &&
            (BitConverter.ToUInt32(b,4)&1)==1 && BitConverter.ToUInt32(b,4)>=0x20081 &&
            BitConverter.ToUInt32(b,4)<0x20000+b.Length && Encoding.ASCII.GetString(b).Contains("XIAOI2C1 "),
            "Expected a XIAO remote-slot image");
    }
    internal static string Crc(byte[] b) {
        uint c=0xffffffff;
        foreach(byte v in b){c^=v;for(int k=0;k<8;k++) c=(c>>1)^((c&1)!=0?0xedb88320u:0u);}
        return (~c).ToString("X8");
    }
    internal static byte[] Sign(byte[] b,bool dial=false) {
        if(dial) DialImage(b); else Image(b);
        byte[] h=Encoding.ASCII.GetBytes(dial?"XIAOI2C1":"OAEUSB01").Concat(BitConverter.GetBytes(b.Length)).Concat(Hash(b)).ToArray();
        using(var key=CngKey.Open(KeyName))
        using(var signer=new ECDsaCng(key)) {
            Check(Hex(key.Export(CngKeyBlobFormat.EccPublicBlob))==Pub,"Wrong Windows signing key");
            return h.Concat(signer.SignHash(Hash(h))).Concat(b).ToArray();
        }
    }
    internal static string Verify(byte[] data) {
        bool dial=Display(data);
        Check(data.Length>=(dial?4204:65644) && data.Length<=0x140000+108 &&
            (dial || Encoding.ASCII.GetString(data,0,8)=="OAEUSB01") &&
            BitConverter.ToInt32(data,8)==data.Length-108,"Invalid package length or type");
        var pk=Enumerable.Range(0,Pub.Length/2).Select(i=>Convert.ToByte(Pub.Substring(i*2,2),16)).ToArray();
        using(var key=CngKey.Import(pk,CngKeyBlobFormat.EccPublicBlob))
        using(var verifier=new ECDsaCng(key))
            Check(verifier.VerifyHash(Hash(data.Take(44).ToArray()),data.Skip(44).Take(64).ToArray()),"Signature rejected");
        var image=data.Skip(108).ToArray();
        Check(Hash(image).SequenceEqual(data.Skip(12).Take(32)),"Firmware digest mismatch");
        if(dial){DialImage(image);return Hex(Hash(image));}
        Image(image);
        return Hex(image.Skip(176).Take(32).ToArray());
    }
}

interface ILink {
    void Speed(int baud);
    string Ask(string text);
    void BootWait();
}
class Wire : ILink, IDisposable {
    readonly SerialPort port;
    public void Speed(int baud){
        port.BaudRate=baud;
        Thread.Sleep(110);
    }
    internal Wire(string name) {
        port=new SerialPort(name,19200){DtrEnable=false,RtsEnable=false,ReadTimeout=15000,WriteTimeout=5000};
        try {port.Open(); Thread.Sleep(1100); port.DiscardInBuffer();}
        catch {port.Dispose();throw;}
    }
    public void Dispose(){port.Dispose();}
    public void BootWait(){Thread.Sleep(6000);port.DiscardInBuffer();}
    public string Ask(string text){
        port.Write(text);
        var reply=new StringBuilder();
        var watch=Stopwatch.StartNew();
        while(watch.ElapsedMilliseconds<15000 && reply.Length<256) {
            int c=port.ReadByte();
            if(c=='#') return reply.ToString();
            if(c>=32 && c<=126)reply.Append((char)c);
        }
        throw new IOException("Missing or invalid reply on "+port.PortName);
    }
}

static class Update {
    static void Check(bool ok,string why){ Package.Check(ok,why); }
    static string Frame(byte[] data) => "!"+Convert.ToBase64String(data)+"\n";
    static string[] Identify(ILink link) {
        Check(link.Ask(":GVP#")=="OpenAstroTracker","Mount identification failed");
        Check(link.Ask(":GX#").StartsWith("Parked,------,",StringComparison.Ordinal),"Mount must be parked with all axes idle");
        var info=link.Ask(":XUI#").Split(',');
        Check((info.Length==4 || (info.Length==5 && info[4]=="F460800")) && info[0]==Package.Target && (info[1]=="app0"||info[1]=="app1")
            && info[3].Length==64,"This controller needs the matching USB updater firmware");
        return info;
    }
    internal static void TestSpeed(ILink link,Action<int,string> progress) {
        var before=Identify(link);
        Check(before.Length==5 && before[2]=="V","Fast firmware unavailable");
        Check(link.Ask(":XU2#")=="SWITCH460800","Fast test declined");
        try {
            link.Speed(460800);
            string reply=link.Ask("!TEST\n");
            var watch=Stopwatch.StartNew();
            byte[] packet=new byte[196];
            for(int i=0;i<128;i++){
                Check(reply=="TEST,"+i,"Unexpected test reply "+reply);
                for(int j=0;j<packet.Length;j++) packet[j]=(byte)(i+j);
                reply=link.Ask(Frame(packet));
            }
            Check(reply=="TESTED","Fast data test failed");
            progress(99,"128 fast frames verified in "+watch.ElapsedMilliseconds+" ms");
        } catch { Thread.Sleep(4200); throw; }
        finally { link.Speed(19200); }
        Check(Identify(link).SequenceEqual(before),"Normal rate did not return");
        progress(100,"460800 verified, back at 19200");
    }
    internal static void Run(ILink link,byte[] pkg,Action<int,string> progress, bool slow=false) {
        string id=Package.Verify(pkg);
        var info=Identify(link);
        Check(info[2]=="V","An earlier update is still pending");
        bool dial=Package.Display(pkg);
        bool fast=!dial && !slow && info.Length==5;
        int size=pkg.Length-108;
        try {
            if(fast){
                Check(link.Ask(":XU2#")=="SWITCH460800","Fast transfer declined");
                link.Speed(460800);
                Check(link.Ask("!FAST\n")=="HEADER","Fast handshake failed");
            } else Check(link.Ask(dial?":XUD#":":XU1#")=="HEADER","Mount refused maintenance mode");
            string reply=link.Ask(Frame(pkg.Take(108).ToArray()));
            for(int pos=0;pos<size;pos+=192){
                Check(reply=="NEXT,"+pos,"Transfer stopped before commit. Mount replied "+reply);
                int n=Math.Min(192,size-pos);
                var frame=new byte[n+4];
                Buffer.BlockCopy(BitConverter.GetBytes(pos),0,frame,0,4);
                Buffer.BlockCopy(pkg,pos+108,frame,4,n);
                reply=link.Ask(Frame(frame));
                if(pos%1920==0) progress((pos+n)*94/size,dial?"Writing the XIAO display slot":fast?"ESP32 at 460800 baud":"ESP32 at 19200 baud");
            }
            Check(reply=="VERIFIED","Controller did not verify the spare image. No commit sent.");
        } catch {
            if(fast) Thread.Sleep(4200); // Wait for the controller's idle fallback before ASCOM.
            throw;
        } finally {
            if(fast) link.Speed(19200);
        }
        if(dial) {
            progress(95,"Verifying XIAO restart");
            Check(link.Ask("!COMMIT\n")=="DISPLAY,"+Package.Crc(pkg.Skip(108).ToArray()),"Display boot not confirmed. Check the display before retrying.");
            Check(Identify(link).SequenceEqual(info),"Mount changed during display transfer");
            progress(100,"XIAO display verified. Mount parked.");
            return;
        }
        progress(95,"Image verified. Rebooting and checking the new firmware");
        Check(link.Ask("!COMMIT\n")=="REBOOT","Could not verify reboot. Check the controller before retrying.");
        link.BootWait();
        var after=Identify(link);
        Check(after[1]!=info[1] && after[2]=="T" && after[3]==id,"Unexpected trial slot or build. No acceptance sent.");
        Check(link.Ask(":GVN#").StartsWith("V") && link.Ask(":XGM#").StartsWith("ESP32,"),
            "New firmware failed its configuration check");
        Check(link.Ask(":XUC#")=="ACCEPTED","Could not verify trial acceptance");
        var final=Identify(link);
        Check(final[1]==after[1] && final[2]=="V" && final[3]==id,"Final image status is unknown");
        progress(100,"Verified on "+final[1]+". Mount parked.");
    }
}
