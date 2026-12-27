using System;
using System.Threading;
using System.Drawing;
using System.Windows.Forms;
using ViceLink;

class Tests {
    static void Check(bool valid, string label) {
        if(!valid) throw new Exception(label);
        Console.WriteLine("PASS: " + label);
    }
    [STAThread]
    static void Main(string[] args) {

        if(args.Length > 0 && args[0]=="ble") {
            using(var link=new Link()) {
                link.Bluetooth=link.Demo=true;
                link.Start();
                for(int i=0;i<30 && !link.Latest.Linked;i++) Thread.Sleep(350);
                Console.WriteLine(link.Latest.Usb+" "+link.Latest.Reply);
                if(!link.Latest.Linked) { Environment.ExitCode=2; return; }
                Check(link.Latest.Data.Mode=='D',"physical BLE");
            }
            return;
        }
        if(args.Length > 0 && args[0] == "full") {
            using(var link = new Link()) {
                link.Start();
                for(int i=0; i<15 && !link.Latest.Linked; i++) Thread.Sleep(300);
                Status s = link.Latest;
                Console.WriteLine(s.Usb + " " + s.Reply + " " + s.Data.Packet);
                Check(s.Linked && s.Data.Mode=='L' && s.Data.Hero==1 && s.Data.Stars==3 &&
                    s.Data.Health==75 && s.Data.Driving && s.Data.Speed==90 && s.Data.Engine==83 &&
                    s.Data.Bond==76 && s.Data.Temper==2 && s.Data.Group==2 && s.Data.Distance==17,
                    "test host -> .asi -> shared memory -> Windows -> physical Flipper -> receipt");
            }
            return;
        }
        if(args.Length > 0 && args[0] == "usb") {
            Console.WriteLine("Detected: " + Flipper.Detect());
            using(var link = new Link()) {
                link.Demo = true; link.Start();
                for(int i=0; i<10 && !link.Latest.Linked; i++) Thread.Sleep(500);
                Status s = link.Latest;
                Check(s.Linked && s.Data.Mode == 'D', s.Usb + " " + s.Reply);
                Thread.Sleep(1700);
                Check(link.Latest.Linked && link.Latest.Data.Packet != s.Data.Packet,"changing demo frames");
                link.Demo = false;
                Thread.Sleep(750);
                Check(link.Latest.Linked && link.Latest.Data.Mode == 'W',"standby acknowledged");
            }
            return;
        }
        if(args.Length==2 && args[0]=="menu") {
            using(var game=new GameReader())
            using(var menu=new MenuChannel()) {
                var current=game.Read();
                uint pid=uint.Parse(args[1]);
                Check(current.Pid==pid && pid!=0,"quick actions on designated test host");
                menu.Snapshot(current);
                menu.SetVehicle(Favorites.ModelKey("hello"));
                Thread.Sleep(260);
                for(int id=1; id<=14; id++) {
                    // Let the host publish the post-arrival context with no marker.
                    if(id==14) Thread.Sleep(260);
                    var snap=new Status {Linked=true, Data=game.Read(), Role=1};
                    uint mask=menu.Snapshot(snap.Data);
                    Check((mask&16383)==(id==14?12287u:16383u) && snap.Data.Pid==pid,"available action "+id);
                    var req=Wire.Send(snap.Data,(byte)id,0,0,mask);
                    byte[] answer=new byte[20];
                    answer[0]=4; answer[1]=(byte)id; answer[2]=1; answer[3]=(byte)(128+id);
                    answer[18]=(byte)'L'; answer[19]=Wire.Crc(answer);
                    Check(!Wire.Read(answer,Wire.Send(snap.Data,(byte)id,0,0,mask,0,true),snap),"context change disarms");
                    Check(Wire.Read(answer,req,snap) && snap.Command==id,"menu wire "+id);
                    var changed=snap.Data; changed.Bits^=4096;
                    Check(menu.Execute(snap,mask,changed,delegate{return false;})==3,"reject changed vehicle");
                    byte result=menu.Execute(snap,mask,game.Read(),delegate{return false;});
                    Check(result==((id==1 || id==2 || id==3 || id==4 || id==8 || id==9 || id==12 || id==13)?1:2),
                          Ui.ActionName(id)+" / "+Ui.ActionResult(result));
                }
            }
            return;
        }
        if(args.Length > 0 && args[0]=="sync") {
            using(var game = new GameReader()) {
                var s=new Status {Data=game.Read(), Role=1, Linked=true, Token=555, Pending=9};
                Check(args.Length==2 && s.Data.Pid==uint.Parse(args[1]),"only the designated test host");
                string tmp=System.IO.Path.Combine("build","test-sync-"+Guid.NewGuid().ToString("N"));
                var sync=new Sync(tmp);
                Check(Sync.Ready(s) && Sync.Target(s)==80,"+4.5 projects +4, keeps remainder");
                var approval=new Approval(s);
                var changed=new Status {Data=s.Data, Role=1, Linked=true, Token=555, Pending=7};
                Check(!approval.Matches(changed),"reject change after confirmation");
                var auto=new AutoTransfer(s);
                var jump=s.Data; ++jump.Session;
                Check(!auto.Accepts(jump) && !auto.Accepts(Frame.Wait) && !auto.Accepts(Frame.Demo(10)),"new save, disconnect and demo disarm");
                Check(auto.Observe(s)==null,"no immediate write");
                Thread.Sleep(1300);
                s=new Status {Data=game.Read(), Role=1, Linked=true, Token=555, Pending=9};
                var accepted=auto.Observe(s);
                Check(accepted!=null && auto.Observe(s)==null,"stable session automatic approval once");
                Console.WriteLine(sync.Apply(accepted,s,delegate {return false;}));
                Check(sync.Receipt(555)==8 && game.Read().Bond==80,"readback before durable receipt");
                Check(new Sync(tmp).Receipt(555)==8 && !sync.Uncertain(555),"restart and resume acknowledgement");
                sync.Apply(approval,s,delegate {return false;});
                Check(sync.Receipt(555)==8,"no duplicate transfer");
                System.IO.File.WriteAllText(System.IO.Path.Combine(tmp,556.ToString("X8")+".txt"),"8 76 80 1\n");
                Check(sync.Uncertain(556) && sync.Receipt(556)==0,"crash before verification blocks retry");
                var saving=new Status { Linked=true, Data=game.Read(), Role=1 };
                Check(auto.SameDevice(saving,sync.Receipt),"SD write in progress keeps auto mode");
                saving.Token=556;
                Check(auto.SameDevice(saving,sync.Receipt),"confirmed token advance after reconnect");
                saving.Token=557;
                Check(!auto.SameDevice(saving,sync.Receipt),"reject unconfirmed token change");
                var report=sync.Inspect(556);
                Check(report!=null && !sync.Resolve(report,s,true),"different device cannot resolve");
                s.Data=game.Read();
                s.Token=556;
                Check(!sync.Resolve(report,s,false) && sync.Resolve(report,s,true) && sync.Receipt(556)==8,"review applied transfer without writing twice");
                System.IO.File.WriteAllText(System.IO.Path.Combine(tmp,557.ToString("X8")+".txt"),"4 80 82 1\n");
                s.Token=557;
                Check(sync.Resolve(sync.Inspect(557),s,false) && !sync.Uncertain(557) && sync.Receipt(557)==0,"archive unapplied transfer");
            }
            return;
        }
        if(args.Length > 0 && args[0] == "host") {
            using(var game = new GameReader()) {
                Frame d = game.Read();
                Check(d.Mode == 'L' && d.Hero == 1 && d.Stars == 3 && d.Speed == 90 &&
                    d.Driving && d.Health == 75 && d.Engine == 83 && d.Bond==76 && d.Tier==3 &&
                    d.Partner==2 && d.Phone && d.Distance==17 && d.Group==2 && d.Temper==2,
                    ".asi -> shared memory -> Windows bridge");
            }
            return;
        }
        if(args.Length > 0 && args[0] == "detect") {
            Console.WriteLine("Detected: " + Flipper.Detect()); return;
        }
        if(args.Length > 0 && args[0] == "render") {
            Ui.English=args.Length>1 && args[1]=="en";
            Application.EnableVisualStyles();
            using(var link = new Link())
            using(var ui = new Dashboard(link))
            using(var bitmap = new Bitmap(ui.Width,ui.Height)) {
                link.Latest = new Status { Usb = "Flipper Zero    /    USB", Linked = true,
                    Data = Frame.Demo(10), Reply = Ui.English?"Lucia   ·   Mood 75    Trust 60    Love 52    Energy 85":"Лусия   ·   Настроение 75    Доверие 60    Любовь 52    Энергия 85",
                    Hint = Ui.English?"Demo • changes only affect the test profile":"Демо • изменения остаются в тестовом профиле" };
                ui.Opacity = 0;
                ui.Show();
                ((Button)ui.Controls[0]).PerformClick();
                for(int i=0; i<105; i++) ui.AddSample(Frame.Demo(20 + i*.2));
                ui.DrawToBitmap(bitmap,new Rectangle(0,0,ui.Width,ui.Height));
                var rect = new Rectangle(ui.PointToScreen(Point.Empty).X - ui.Left,
                    ui.PointToScreen(Point.Empty).Y - ui.Top, ui.ClientSize.Width, ui.ClientSize.Height);
                using(var client = bitmap.Clone(rect,bitmap.PixelFormat)) client.Save(Ui.English?"build/dashboard-en.png":"build/dashboard.png");
            }
            return;
        }
        string directory=System.IO.Path.Combine("build","favorite-"+Guid.NewGuid().ToString("N"));
        System.IO.Directory.CreateDirectory(directory);
        Check(ViseSetup.FromConfig("{\"paths\":{\"larpExe\":\"C:/My game/test.exe\"}}")==@"C:\My game" &&
              ViseSetup.FromConfig("{")==null && ViseSetup.FromConfig("{\"paths\":{\"larpExe\":\"//server/file\"}}")==null,"launcher folder and malformed config");
        Check(ViseSetup.Check(directory)==ViseSetup.State.Missing,"VISE missing");
        System.IO.File.WriteAllText(System.IO.Path.Combine(directory,"vise_core.dll"),"");
        Check(ViseSetup.Check(directory)==ViseSetup.State.NoPlugins,"plugins missing");
        string plugins=System.IO.Path.Combine(directory,"plugins");
        System.IO.Directory.CreateDirectory(plugins);
        Check(ViseSetup.Check(directory)==ViseSetup.State.NoLink,"link missing");
        System.IO.File.WriteAllText(System.IO.Path.Combine(plugins,"ViceLink.asi.disabled"),"");
        Check(ViseSetup.Check(directory)==ViseSetup.State.Disabled,"link disabled");
        System.IO.File.WriteAllText(System.IO.Path.Combine(plugins,"ViceLink.asi"),"");
        Check(ViseSetup.Check(directory)==ViseSetup.State.Installed,"custom VISE folder");
        var path=System.IO.Path.Combine(directory,"favorites.json");
        var favorites=new Favorites(path);
        System.IO.File.WriteAllText(path,"{\"favorites\":[\" HeLLo \",\"other\"]}");
        favorites.Refresh(0);
        Check(favorites.Name=="hello" && favorites.Model==0xcbd8a7b341bd9b02UL,"top favorite and VISE model key");
        System.IO.File.WriteAllText(path,"{\"favorites\":[\"bar\"]}");
        favorites.Refresh(1000);
        Check(favorites.Name=="bar","favorite updates");
        System.IO.File.WriteAllText(path,"{");
        favorites.Refresh(2000);
        Check(favorites.Model==0,"never reuse stale favorites");
        Check(Frame.Decode((123UL<<32) | 0x40000001u,124).Hero == 1,"fresh frame");
        Check(!Frame.Decode((123UL<<32) | 0x40000001u,2124).Active,"stale frame");
        Check(Frame.Decode((0xfffffff0UL<<32) | 0x40000002u,15).Hero == 2,"clock rollover");
        Check(!Frame.Decode(0,0).Active,"no frame");
        Check(!Frame.Decode(0x40000003,3).Active,"invalid hero");
        byte[] wait=Wire.Send(Frame.Wait,1,123,4);
        Check(Wire.Hex(wait)=="0401570000000000000000000000000000000038","USB and BLE common frame");
        string reply="VL4/0401000B00000000000004007DCD31093A0057F7";
        var data=Wire.Parse(reply);
        var state=new Status();
        Check(Wire.Read(data,wait,state) && state.Role==0 && state.Token!=0,"physical receipt");
        data[1]++; data[19]=Wire.Crc(data);
        Check(!Wire.Read(data,wait,state),"stale receipt");
        data[1]--; Check(!Wire.Read(data,wait,state),"bad CRC");
        Check(Wire.Parse("VL4/ERR")==null && Wire.Parse(reply+"00")==null,"length checks");
        var demo=Wire.Send(Frame.Demo(10),1,1234,10);
        Check(BitConverter.ToUInt32(demo,11)==0 && BitConverter.ToInt16(demo,15)==0,"no demo receipt");
        Check(!MenuChannel.Allowed(Frame.Demo(10),1,4095) && !MenuChannel.Allowed(Frame.Wait,1,4095),"no menu in DEMO or standby");
        Check(Frame.Demo(10).Stars==3 && Frame.Demo(10).Hero==1 && Frame.Demo(26).Hero==2 &&
            !Frame.Demo(26).Driving && Frame.Demo(26).Mode=='D',"demo cycle");
    }
}
