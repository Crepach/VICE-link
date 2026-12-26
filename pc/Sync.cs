using System;
using System.IO;
using System.IO.MemoryMappedFiles;
using System.Diagnostics;
using System.Text;
using System.Threading;

namespace ViceLink {
    // A user approval is valid for one snapshot and one running game only.
    internal sealed class Approval {
        public readonly Status Snapshot;
        public readonly Stopwatch Age=Stopwatch.StartNew();
        public Approval(Status status) { Snapshot=status; }
        public bool Matches(Status s) {
            var a=Snapshot;
            return Age.ElapsedMilliseconds<2500 && Sync.Ready(a) && Sync.Ready(s) &&
                a.Token==s.Token && a.Pending==s.Pending && a.Data.Pid==s.Data.Pid &&
                a.Data.Session==s.Data.Session && a.Role==s.Role && a.Data.Bond==s.Data.Bond;
        }
    }

    // Only the worker advances a watch. Disabling it from the UI cancels future sends.
    internal sealed class AutoTransfer {
        readonly uint pid,session;
        uint token;
        Approval stable;
        bool attempted;
        public AutoTransfer(Status s) {
            pid=s.Data.Pid; session=s.Data.Session; token=s.Token;
        }
        public bool Accepts(Frame f) {
            return f.Mode=='L' && f.Pid==pid && f.Session!=0 && f.Session==session;
        }
        public void Pause() { stable=null; }
        public bool SameDevice(Status s,Func<uint,short> receipt) {
            if(!Accepts(s.Data)) return false;
            if(!s.Linked || s.Token==0) return true;
            if(s.Token==token) return true;
            uint next=token==uint.MaxValue?1:token+1;
            // A successful SD write usually has an intermediate zero-token frame.
            // Check the previous token's durable receipt, even after a reconnect.
            if(s.Token!=next || receipt(token)==0) return false;
            token=next; stable=null; attempted=false;
            return true;
        }
        public Approval Observe(Status s) {
            if(!Accepts(s.Data) || !Sync.Ready(s) || s.Token!=token || attempted ||
               s.Command!=0 || s.Blocked) { stable=null; return null; }
            if(stable==null || !stable.Matches(s)) { stable=new Approval(s); return null; }
            if(stable.Age.ElapsedMilliseconds<1200 || stable.Snapshot.Data.Stamp==s.Data.Stamp) return null;
            attempted=true;
            return new Approval(s);
        }
    }

    internal sealed class Review {
        public uint Token;
        public int Before,After;
        public string Record;
    }

    internal sealed class Sync {
        readonly string folder;
        public Sync(string folder) { this.folder=folder; }
        public static int Target(Status s) {
            return Math.Max(0,Math.Min(100,s.Data.Bond+s.Pending/2));
        }
        public static bool ValidSession(Status s) {
            var f=s.Data;
            return s.Linked && f.Mode=='L' && !f.Menu && f.Pid!=0 && f.Hero>0 &&
                   f.Hero==s.Role && f.Partner==3-f.Hero && f.Bond<=100 && s.Token!=0 &&
                   f.Session!=0 && f.Health>0 && f.Health<=100;
        }
        public static bool Ready(Status s) {
            return ValidSession(s) && Target(s)!=s.Data.Bond;
        }
        string Log(uint token) { return Path.Combine(folder,token.ToString("X8")+".txt"); }
        static void Record(string path,string line,FileMode mode) {
            using(var file=new FileStream(path,mode,FileAccess.Write,FileShare.None)) {
                var bytes=Encoding.ASCII.GetBytes(line+"\n");
                file.Write(bytes,0,bytes.Length);
                file.Flush(true);
            }
        }
        public short Receipt(uint token) {
            if(token==0 || !File.Exists(Log(token))) return 0;
            var lines=File.ReadAllLines(Log(token));
            short amount;
            if(lines.Length==2 && lines[1]=="verified" && short.TryParse(lines[0].Split(' ')[0],out amount)
               && amount!=0 && amount%2==0 && Math.Abs((int)amount)<=200) return amount;
            return 0;
        }
        public bool Uncertain(uint token) {
            return token!=0 && File.Exists(Log(token)) && Receipt(token)==0;
        }
        public Review Inspect(uint token) {
            if(!Uncertain(token)) return null;
            var rows=File.ReadAllLines(Log(token));
            if(rows.Length!=1) return null;
            string[] fields=rows[0].Split(' ');
            int before,after,amount;
            if(fields.Length<4 || !int.TryParse(fields[0],out amount) ||
               !int.TryParse(fields[1],out before) || !int.TryParse(fields[2],out after) ||
               before<0 || before>100 || after<0 || after>100 || before==after ||
               (after-before)*2!=amount) return null;
            return new Review { Token=token, Before=before, After=after, Record=rows[0] };
        }
        public bool Resolve(Review report,Status s,bool applied) {
            if(report==null || !ValidSession(s) || s.Token!=report.Token ||
               s.Data.Bond!=(applied?report.After:report.Before)) return false;
            var current=Inspect(report.Token);
            if(current==null || current.Record!=report.Record) return false;
            var path=Log(report.Token);
            if(applied) Record(path,File.ReadAllText(path).EndsWith("\n")?"verified":"\nverified",FileMode.Append);
            else File.Move(path,path+"."+DateTime.UtcNow.Ticks+".not-applied");
            return true;
        }
        public string Apply(Approval approval, Status s, Func<bool> canceled) {
            if(!approval.Matches(s) || canceled()) return Ui.T("Данные изменились. Подтвердите заново","Data changed. Confirm again");
            string path=Log(s.Token);
            if(File.Exists(path)) return Ui.T("Операция уже в журнале. Повтор исключён","Already logged. Duplicate prevented");
            int target=Target(s), amount=(target-s.Data.Bond)*2;
            Directory.CreateDirectory(folder);
            using(var file=MemoryMappedFile.OpenExisting(@"Local\ViceLink.Bond.2",MemoryMappedFileRights.ReadWrite))
            using(var box=file.CreateViewAccessor(0,32,MemoryMappedFileAccess.ReadWrite)) {
                if(box.ReadUInt64(0)!=s.Data.Pid || box.ReadUInt64(8)!=0)
                    return Ui.T("Другая сессия или плагин занят","Session changed or plugin busy");
                Record(path,amount+" "+s.Data.Bond+" "+target+" "+s.Data.Pid+" "+DateTime.UtcNow.ToString("O"),FileMode.CreateNew);
                uint tick=unchecked((uint)Environment.TickCount);
                if(canceled() || !approval.Matches(s) || box.ReadUInt64(0)!=s.Data.Pid ||
                   tick==0 || tick==(box.ReadUInt64(16)>>32)) {
                    File.Delete(path);
                    return Ui.T("Сессия изменилась. Отменено","Session changed. Cancelled");
                }
                ulong command=((ulong)tick<<32) | 0x564c0000u | (uint)(target<<9 | s.Data.Bond<<2 | s.Role);
                box.Write(24,(ulong)s.Data.Session);
                box.Write(8,command);
                var sw=Stopwatch.StartNew();
                while(sw.ElapsedMilliseconds<2400 && box.ReadUInt64(0)==s.Data.Pid) {
                    var reply=box.ReadUInt64(16);
                    if(reply>>32==tick) {
                        if((uint)reply==1) {
                            Record(path,"verified",FileMode.Append);
                            return Ui.T("Подтверждено игрой   ·   ","Verified in game   ·   ")+s.Data.Bond+" → "+target;
                        }
                        if((uint)reply==2) {
                            File.Delete(path);
                            return Ui.T("Изменение заблокировано или данные устарели","Blocked or out of date");
                        }
                        break;
                    }
                    Thread.Sleep(35);
                }
            }
            return Ui.T("Проверьте значение вручную. Повтор приостановлен","Check the value manually. Retry paused");
        }
    }
}
