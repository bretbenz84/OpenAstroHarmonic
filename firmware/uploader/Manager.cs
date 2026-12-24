static class Maintenance {
    static object Api(string field,string value=null) {
        string ids="ClientID=47325&ClientTransactionID=1";
        var req=(HttpWebRequest)WebRequest.Create("http://127.0.0.1:11111/api/v1/telescope/0/"+field+(value==null?"?"+ids:""));
        req.Proxy=null;req.AllowAutoRedirect=false;req.Timeout=9000;req.ReadWriteTimeout=9000;
        if(value!=null){
            req.Method="PUT"; req.ContentType="application/x-www-form-urlencoded";
            var bytes=Encoding.ASCII.GetBytes(ids+"&Connected="+value);
            req.ContentLength=bytes.Length;
            using(var writer=req.GetRequestStream())writer.Write(bytes,0,bytes.Length);
        }
        using(var resp=req.GetResponse())
        using(var stream=new StreamReader(resp.GetResponseStream())){
            var data=new JavaScriptSerializer().Deserialize<Dictionary<string,object>>(stream.ReadToEnd());
            Package.Check(Convert.ToInt32(data["ErrorNumber"])==0,"ASCOM "+field+": "+data["ErrorMessage"]);
            return data.ContainsKey("Value")?data["Value"]:null;
        }
    }
    static bool Running(string name)=>Process.GetProcessesByName(name).Length>0;
    internal static void Install(string port,byte[] package,Action<int,string> progress,bool slow=false,bool testSpeed=false) {
        Package.Verify(package);
        foreach(string app in new[]{"NINA","phd2","OATControl"})
            Package.Check(!Running(app),"Close "+app+" and try again.");
        Directory.CreateDirectory(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),"TelescopeStartup"));
        using(var guard=File.Open(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),
             "TelescopeStartup","motion.lock"),FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None)){
            bool restore=false;
            bool committed=false;
            bool accepted=false;
            try{
                if(Running("RemoteServer")){
                    Package.Check((string)Api("name")=="OAT ASCOM","Unexpected ASCOM device");
                    if((bool)Api("connected")){
                        Package.Check(!(bool)Api("tracking") && !(bool)Api("slewing"),"Mount is busy");
                        restore=true;
                        Api("connected","false");
                        Package.Check(!(bool)Api("connected"),"ASCOM still connected");
                        Thread.Sleep(1200);
                    }
                }
                using(var link=new Wire(port)){
                    if(testSpeed) Update.TestSpeed(link,progress);
                    else Update.Run(link,package,(n,s)=>{if(n>=95 && !Package.Display(package)) committed=true; progress(n,s);},slow);
                    accepted=true;
                }
            }finally{
                if(restore && (!committed || accepted)){
                    Thread.Sleep(1500);
                    try{
                        Api("connected","true");
                        Package.Check((bool)Api("connected"),"ASCOM did not reconnect");
                        Api("rightascension");
                    } catch(Exception e) {
                        throw new IOException((accepted?"Update verified. ":"Check the controller. ")+"ASCOM reconnect failed. "+e.Message);
                    }
                }
            }
        }
    }
}

class Manager : Form {
    ComboBox ports=new ComboBox{DropDownStyle=ComboBoxStyle.DropDownList};
    Button pick=new Button{Text="Choose package..."};
    CheckBox safe=new CheckBox{Text="Mount parked, motor power isolated, controller powered and USB stable."};
    CheckBox legacy=new CheckBox{Text="Use 19200 baud (slow fallback)"};
    Button start=new Button{Text="Install update",Enabled=false};
    ProgressBar bar=new ProgressBar();
    Label status=new Label{Text="Close OAT Control, N.I.N.A. and PHD2. Disconnect Stellarium. Allow up to 6 minutes."};
    Label selected=new Label{Text="Choose a signed .oae file",AutoEllipsis=true};
    byte[] package;
    bool busy;
    void Place(Control c,int x,int y,int w,int h){c.SetBounds(x,y,w,h);Controls.Add(c);}
    void Enable(){start.Enabled=!busy&&safe.Checked&&package!=null&&ports.SelectedItem!=null;}
    Manager(){
        Text="OAE Firmware Manager";Font=new Font("Segoe UI",10);ClientSize=new Size(600,332);
        MaximizeBox=false;FormBorderStyle=FormBorderStyle.FixedDialog;StartPosition=FormStartPosition.CenterScreen;
        Place(new Label{Text="OpenAstroExplorer   /   USB update",Font=new Font("Segoe UI",15,FontStyle.Bold)},20,15,555,38);
        Place(ports,20,65,120,32);Place(pick,155,62,172,32);
        Place(selected,20,106,555,28);Place(safe,20,144,558,32);Place(bar,20,185,556,20);
        Place(status,20,218,556,55);Place(legacy,20,277,340,38);Place(start,393,277,182,38);
        ports.Items.AddRange(SerialPort.GetPortNames());

        ports.SelectedIndexChanged+=(s,e)=>{safe.Checked=false;Enable();};
        safe.CheckedChanged+=(s,e)=>Enable();
        pick.Click+=(s,e)=>{
            using(var dlg=new OpenFileDialog{Filter="OAE signed firmware|*.oae",InitialDirectory=AppDomain.CurrentDomain.BaseDirectory}){
                if(dlg.ShowDialog()!=DialogResult.OK)return;
                safe.Checked=false;package=null;Enable();
                try{
                    Package.Check(new FileInfo(dlg.FileName).Length<=0x140000+108,"Package too large");
                    var data=File.ReadAllBytes(dlg.FileName);
                    string id=Package.Verify(data);package=data;selected.Text=(Package.Display(data)?"XIAO   /   ":"ESP32   /   ")+Path.GetFileName(dlg.FileName)+"   /   "+id.Substring(0,12);
                    status.Text="Signature verified. Keep controller power and USB connected throughout the update.";
                }catch(Exception err){selected.Text="No valid package selected";status.Text=err.Message;}
            }
        };
        FormClosing+=(s,e)=>{if(busy)e.Cancel=true;};
        start.Click+=async(s,e)=>{
            busy=true;ports.Enabled=pick.Enabled=safe.Enabled=start.Enabled=false;bar.Value=0;
            bool slow=legacy.Checked;legacy.Enabled=false;
            string port=(string)ports.SelectedItem;
            status.Text="Checking ASCOM and the controller...";
            try{
                await Task.Run(()=>Maintenance.Install(port,package,(n,msg)=>BeginInvoke(new Action(()=>{bar.Value=n;status.Text=msg;})),slow));
                status.Text="Update verified. The mount is parked. You can close this window.";
            }catch(Exception err){
                status.Text=err.Message;
                MessageBox.Show(this,err.Message+"\nKeep motor power isolated. If the board rebooted, allow 90 seconds for trial recovery before reconnecting.","Check update",MessageBoxButtons.OK,MessageBoxIcon.Warning);
            }finally{busy=false;legacy.Enabled=true;safe.Checked=false;ports.Enabled=pick.Enabled=safe.Enabled=true;Enable();}
        };
    }
    [STAThread] static void Main(){Application.EnableVisualStyles();Application.Run(new Manager());}
}
