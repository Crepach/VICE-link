using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.IO.MemoryMappedFiles;
using System.IO.Ports;
using System.Threading;
using Microsoft.Win32;

namespace ViceLink {
    internal struct Frame {
        public uint Bits;
        public uint Social, Pid, Stamp, Session;
        public int Bond { get { return (int)(Social & 127); } }
        public int Tier { get { return (int)(Social >> 7 & 3); } }
        public int Temper { get { return (int)(Social >> 9 & 3); } }
        public int Group { get { return (int)(Social >> 11 & 3); } }
        public bool Phone { get { return (Social & 8192) != 0; } }
        public int Partner { get { return (int)(Social >> 14 & 3); } }
        public int Distance { get { return (int)(Social >> 16); } }
        public string PartnerName { get { return Hero==1 ? Ui.T("Лусия","Lucia") : Hero==2 ? Ui.T("Джейсон","Jason") : Ui.T("Напарник","Partner"); } }
        public char Mode; // W = waiting, L = live, D = demo
        public int Hero { get { return (int)(Bits & 3); } }
        public int Health { get { return (int)(Bits >> 2 & 127); } }
        public int Stars { get { return (int)(Bits >> 9 & 7); } }
        public bool Driving { get { return (Bits & 4096) != 0; } }
        public int Speed { get { return (int)(Bits >> 13 & 1023); } }
        public int Engine { get { return (int)(Bits >> 23 & 127); } }
        public bool Menu { get { return Bits >= 0x80000000; } }
        public bool Active { get { return Mode == 'L' || Mode == 'D'; } }
        public string Packet { get { return Wire.Hex(Wire.Send(this,0,0,0)); } }
        public static Frame Wait { get { return new Frame { Mode = 'W' }; } }

        public static Frame Decode(ulong raw, uint now) {
            uint age = unchecked(now - (uint)(raw >> 32));
            Frame f = new Frame { Mode = 'L', Bits = (uint)raw, Stamp = (uint)(raw >> 32) };
            if(age > 2000 || (f.Bits & (1u << 30)) == 0 || f.Hero > 2 ||
                (f.Health > 100 && f.Health != 127) || (f.Engine > 100 && f.Engine != 127))
                return Wait;
            return f;
        }

        public static Frame Demo(double seconds) {
            double t = seconds % 30;
            bool car = t < 24;
            uint speed = (uint)(car ? (t<1.6 ? 0 : 195 * Math.Pow(Math.Sin((t-1.6) * Math.PI / 22.4), 2)) : 5);
            uint stars = t >= 8 && t < 20 ? (t < 16 ? 3u : 1u) : 0u;
            uint hero = t < 15 ? 1u : 2u;
            uint hp = t < 12 || t >= 24 ? 96u : 64u;
            uint engine = car ? (uint)(99 - t) : 127u;
            bool together = t >= 15;
            uint bond = 72;
            uint metres = together ? 4u : 320u;
            return new Frame { Mode = 'D',
                Social = bond | 3u<<7 | (stars > 0 ? 1u : 3u)<<9 | (together ? 2u : 1u)<<11 |
                    1u<<13 | (3-hero)<<14 | metres<<16,
                Bits = 1u << 30 | hero | hp << 2 | stars << 9 |
                (car ? 4096u : 0u) | speed << 13 | engine << 23 };
        }
    }

    internal sealed class GameReader : IDisposable {
        MemoryMappedFile file;
        MemoryMappedViewAccessor view;
        public Frame Read() {
            if(view == null) {
                try {
                    file = MemoryMappedFile.OpenExisting(@"Local\ViceLink.Telemetry.2", MemoryMappedFileRights.Read);
                    view = file.CreateViewAccessor(0, 24, MemoryMappedFileAccess.Read);
                } catch(FileNotFoundException) { return Frame.Wait; }
            }
            for(int i=0; i<3; ++i) {
                ulong raw = view.ReadUInt64(0), partner = view.ReadUInt64(8);
                ulong owner=view.ReadUInt64(16);
                uint pid=(uint)owner;
                if((raw >> 32) != (partner >> 32) || view.ReadUInt64(0) != raw || owner!=view.ReadUInt64(16)) continue;
                Frame f = Frame.Decode(raw, unchecked((uint)Environment.TickCount));
                if(!f.Active || pid==0) return Frame.Wait;
                f.Social = (uint)partner;
                f.Pid = pid;
                f.Session=(uint)(owner>>32);
                return f;
            }
            return Frame.Wait;
        }

        public void Dispose() {
            if(view != null) view.Dispose();
            if(file != null) file.Dispose();
            view = null;
            file = null;
        }
    }

    internal static class Flipper {
        // Only match a Flipper composite device and its own CDC interface.
        const string Usb = @"SYSTEM\CurrentControlSet\Enum\USB\VID_0483&PID_5740";
        static string Port(RegistryKey node, string[] active) {
            using(var param = node.OpenSubKey("Device Parameters")) {
                if(param == null) return null;
                string p = param.GetValue("PortName") as string;
                return p != null && Array.IndexOf(active,p) >= 0 ? p : null;
            }
        }
        public static string Detect() {
            var found = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            var active = SerialPort.GetPortNames();
            using(var devices = Registry.LocalMachine.OpenSubKey(Usb))
            using(var interfaces = Registry.LocalMachine.OpenSubKey(Usb + "&MI_00")) {
                if(devices == null) return null;
                foreach(var instance in devices.GetSubKeyNames()) {
                    if(!instance.StartsWith("flip_", StringComparison.OrdinalIgnoreCase)) continue;
                    using(var node = devices.OpenSubKey(instance)) {
                        if(node == null) continue;
                        string p = Port(node, active);
                        if(p != null) found.Add(p);
                        string container = node.GetValue("ContainerID") as string;
                        if(interfaces == null || String.IsNullOrEmpty(container)) continue;
                        foreach(var id in interfaces.GetSubKeyNames()) {
                            using(var child = interfaces.OpenSubKey(id)) {
                                if(child == null || !container.Equals(child.GetValue("ContainerID"))) continue;
                                p = Port(child, active);
                                if(p != null) found.Add(p);
                            }
                        }
                    }
                }
            }
            if(found.Count == 1) foreach(var p in found) return p;
            return null;
        }
    }

    internal sealed class Status {
        public Frame Data = Frame.Wait;
        public string Usb = Ui.T("Поиск Flipper…","Looking for Flipper…"), Reply = "";
        public bool Linked;
        public uint Token;
        public int Pending,Role,Command;
        public bool Blocked;
        public Review Dispute;
        public string Favorite="";
        public string Hint = Ui.T("Тамагочи работает и без подключения","Your companion also works offline");
    }

    internal sealed class Link : IDisposable {
        readonly GameReader game = new GameReader();
        readonly Stopwatch clock = Stopwatch.StartNew();
        SerialPort port;
        BleLink ble;
        long nextAttempt;
        double demoStart;
        bool wasDemo,usingBle;
        byte sequence,menuResult;
        uint menuPid,previousContext,previousPid;
        int menuHero,activeAction;
        readonly Favorites favorites=new Favorites();
        readonly MenuChannel menu=new MenuChannel();
        readonly Sync sync = new Sync(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"ViceLink","sync"));
        Approval request;
        AutoTransfer automatic;
        public bool Automatic { get { return Volatile.Read(ref automatic)!=null; } }
        public void SetAutomatic(Status s) {
            Interlocked.Exchange(ref automatic,s!=null && !Demo && !s.Blocked && Sync.ValidSession(s)?new AutoTransfer(s):null);
        }
        Status resolution;
        public void ReviewCurrent(Status s) {
            SetAutomatic(null);
            if(s.Dispute!=null) Interlocked.CompareExchange(ref resolution,s,null);
        }
        static bool Fresh(Frame f,Status s) {
            return f.Mode=='L' && f.Pid==s.Data.Pid && f.Session==s.Data.Session &&
                f.Hero==s.Role && f.Bond==s.Data.Bond && !f.Menu &&
                unchecked((uint)Environment.TickCount-f.Stamp)<500;
        }
        string notice;
        long noticeUntil;
        public void Confirm(Status s) { Interlocked.CompareExchange(ref request,new Approval(s),null); }
        public volatile bool Demo, Bluetooth;
        public volatile Status Latest = new Status();
        volatile bool stopping;
        Thread worker;

        public void Start() {
            worker = new Thread(Run) { IsBackground = true, Name = "Vice Link" };
            worker.Start();
        }
        void ReleasePort() {
            menu.Cancel();
            if(port!=null) {
                try { port.Dispose(); } catch(IOException) {}
                port=null;
            }
            if(ble!=null) { ble.Dispose(); ble=null; }
        }
        static bool Exchange(SerialPort device, byte[] request, Status status) {
            device.Write("vlink " + Wire.Hex(request) + "\r");
            var timeout = Stopwatch.StartNew();
            while(timeout.ElapsedMilliseconds < 700) {
                string line = device.ReadLine().Trim();
                if(line.Contains("could not find command") || line.Contains("VL4/ERR") || line.Contains("VL3/ERR"))
                    return false;
                if(Wire.Read(Wire.Parse(line),request,status)) return true;
            }
            return false;
        }
        void Update(Status s) {
            if(usingBle!=Bluetooth) {
                ReleasePort();
                usingBle=Bluetooth;
                nextAttempt=0;
            }
            double now = clock.Elapsed.TotalSeconds;
            bool demo = Demo;
            if(demo != wasDemo) demoStart = now;
            wasDemo = demo;
            s.Data = demo ? Frame.Demo(now - demoStart) : game.Read();
            if(!demo) {
                favorites.Refresh(clock.ElapsedMilliseconds);
                s.Favorite=favorites.Name;
            }
            AutoTransfer watch=Volatile.Read(ref automatic);
            if(watch!=null && !watch.Accepts(s.Data)) {
                Interlocked.CompareExchange(ref automatic,null,watch);
                watch=null;
            }
            if(watch!=null && !Latest.Linked) watch.Pause();
            if(clock.ElapsedMilliseconds < nextAttempt) { s.Usb = Latest.Usb; return; }
            if(usingBle && ble==null) {
                ble=new BleLink();
                ble.Open();
            } else if(!usingBle && port==null) {
                string name = Flipper.Detect();
                if(name == null) {
                    s.Usb = Ui.T("Подключите один Flipper Zero по USB","Connect one Flipper Zero via USB");
                    nextAttempt = clock.ElapsedMilliseconds + 1500;
                    return;
                }
                port = new SerialPort(name, 115200) { DtrEnable = true, ReadTimeout = 700, WriteTimeout = 450 };
                port.Open();
                Thread.Sleep(320);
                port.DiscardInBuffer();
            }
            if(stopping || usingBle!=Bluetooth || Demo!=demo) return;
            if(!demo) s.Data=game.Read();
            uint id=Latest.Linked && s.Data.Mode=='L' ? Latest.Token : 0;
            short amount=0;
            try { amount=sync.Receipt(id); }
            catch(IOException) { id=0; }
            catch(UnauthorizedAccessException) { id=0; }
            uint info=menu.Snapshot(s.Data);
            if(s.Data.Mode=='L') menu.SetVehicle(favorites.Model);
            if(menu.Busy) {
                menuResult=menu.Poll(info,stopping || Demo || menuPid!=s.Data.Pid || menuHero!=s.Data.Hero);
                if(menuResult!=0) {
                    notice=Ui.ActionName(activeAction)+"   /   "+Ui.ActionResult(menuResult);
                    noticeUntil=clock.ElapsedMilliseconds+3500;
                }
            }
            byte result=menuPid==s.Data.Pid && menuHero==s.Data.Hero ? menuResult : (byte)0;
            menuResult=0;
            bool changed=!Latest.Linked || previousPid!=s.Data.Pid || previousContext!=(info>>16);
            var data=Wire.Send(s.Data,++sequence,amount==0?0:id,amount,info,result,changed);
            previousContext=info>>16;
            previousPid=s.Data.Pid;
            s.Linked=usingBle?ble.Exchange(data,s):Exchange(port,data,s);
            var approval=Interlocked.Exchange(ref request,null);
            if(s.Linked) {
                s.Usb="Flipper Zero    /    "+(usingBle?"BLE    "+ble.Name:port.PortName);
                try {
                    if(watch!=null && !watch.SameDevice(s,sync.Receipt)) {
                        Interlocked.CompareExchange(ref automatic,null,watch);
                        watch=null;
                    }
                    var review=Interlocked.Exchange(ref resolution,null);
                    s.Blocked=sync.Uncertain(s.Token);
                    if(s.Blocked) s.Dispute=sync.Inspect(s.Token);
                    bool byRule=false;
                    if(!menu.Busy && watch!=null && !s.Blocked && approval==null && review==null && sync.Receipt(s.Token)==0) {
                        approval=watch.Observe(s);
                        byRule=approval!=null;
                    }
                    if(review!=null) {
                        bool ok=!Demo && !stopping && !Automatic && Fresh(game.Read(),s) &&
                            review.Data.Bond==s.Data.Bond && review.Data.Session==s.Data.Session && review.Data.Pid==s.Data.Pid &&
                            sync.Resolve(review.Dispute,s,review.Data.Bond==review.Dispute.After);
                        notice=ok?Ui.T("Сверка завершена. Автоперенос выключен","Reviewed. Automatic transfer off"):
                            Ui.T("Состояние изменилось. Нужна повторная сверка","State changed. Review again");
                        noticeUntil=clock.ElapsedMilliseconds+4000;
                    } else if(s.Command!=0) {
                        menuPid=s.Data.Pid;
                        menuHero=s.Role;
                        activeAction=s.Command;
                        ulong before=favorites.Model;
                        if(activeAction==14) favorites.Refresh(clock.ElapsedMilliseconds,true);
                        menuResult=before!=favorites.Model?(byte)3:
                            menu.Begin(s,info,game.Read(),delegate { return stopping || Demo || usingBle!=Bluetooth; });
                        notice=Ui.ActionName(s.Command)+"   /   "+(menuResult==0?Ui.T("Выполняю…","In progress…"):Ui.ActionResult(menuResult));
                        noticeUntil=clock.ElapsedMilliseconds+3500;
                    } else if(approval!=null && !menu.Busy) {
                        notice=sync.Apply(approval,s,delegate { return stopping || Demo || usingBle!=Bluetooth ||
                            (byRule && Volatile.Read(ref automatic)!=watch) || !Fresh(game.Read(),s); });
                        if(byRule && sync.Receipt(s.Token)==0) Interlocked.CompareExchange(ref automatic,null,watch);
                        noticeUntil=clock.ElapsedMilliseconds+5500;
                    }
                    if(s.Token!=0 && sync.Uncertain(s.Token)) {
                        SetAutomatic(null);
                        s.Blocked=true;
                        s.Dispute=sync.Inspect(s.Token);
                        s.Hint=Ui.T("Проверьте журнал синхронизации. Повтор приостановлен","Check the sync journal. Retry paused");
                    }
                    if(clock.ElapsedMilliseconds<noticeUntil) s.Hint=notice;
                } catch(FileNotFoundException) {
                    notice=Ui.T("Канал записи недоступен. Проверьте ViceLink.asi","Write channel unavailable. Check ViceLink.asi");
                    noticeUntil=clock.ElapsedMilliseconds+5500;
                    s.Hint=notice;
                } catch(Exception) {
                    s.Blocked=true;
                    s.Hint=Ui.T("Синхронизация недоступна. Проверьте журнал и версию плагина","Sync unavailable. Check the journal and plugin version");
                }
            }
            else {
                menu.Cancel();
                s.Usb = usingBle ? Ui.T("Включите BLE в настройках Vice Link","Enable BLE in Vice Link settings") :
                    Ui.T("Откройте Vice Link 1.0 на Flipper в режиме USB","Open Vice Link 1.0 on Flipper in USB mode");
                nextAttempt = clock.ElapsedMilliseconds + 1400;
            }
        }
        void Run() {
            try {
                while(!stopping) {
                    Status s = new Status();
                    try { Update(s); }
                    catch(Exception error) {
                        s.Usb = usingBle ? (error is IOException ? error.Message : Ui.T("Нет ответа BLE. Проверьте сопряжение","No BLE response. Check pairing")) :
                            error is UnauthorizedAccessException ? Ui.T("Порт занят. Закройте qFlipper","Port busy. Close qFlipper") :
                            error is TimeoutException ? Ui.T("Нет ответа. Откройте Vice Link на Flipper","No reply. Open Vice Link on Flipper") :
                            Ui.T("USB недоступен. Повторное подключение…","USB unavailable. Reconnecting…");
                        ReleasePort();
                        game.Dispose();
                        nextAttempt = clock.ElapsedMilliseconds + 1800;
                    }
                    Latest = s;
                    Thread.Sleep(190);
                }
            } finally { ReleasePort(); game.Dispose(); menu.Dispose(); }
        }
        public void Dispose() {
            stopping = true;
            if(worker != null) worker.Join(2000);
        }
    }
}
