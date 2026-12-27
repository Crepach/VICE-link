using System;
using System.IO;
using System.IO.MemoryMappedFiles;
using System.Threading;

namespace ViceLink {
    // Separate from the durable relationship journal. Never enqueue, retry or restore menu input.
    internal sealed class MenuChannel : IDisposable {
        MemoryMappedFile file;
        MemoryMappedViewAccessor box;
        uint owner,issued,startingContext;
        int activeId;
        public bool Busy { get { return issued!=0; } }
        public void Cancel() {
            if(Busy && box!=null && box.ReadUInt64(0)==owner) box.Write(40,0UL);
            issued=0;
        }
        public void SetVehicle(ulong model) {
            if(box!=null && box.ReadUInt64(0)==owner && box.ReadUInt64(32)!=model)
                box.Write(32,model);
        }
        public void Dispose() {
            Cancel();
            if(box!=null) box.Dispose();
            if(file!=null) file.Dispose();
            box=null;
            file=null;
            owner=0;
        }
        public uint Snapshot(Frame f) {
            if(f.Mode!='L' || f.Menu || f.Hero==0 || f.Pid==0 || f.Health<1 || f.Health>100) return 0;
            try {
                if(owner!=f.Pid || box==null || box.ReadUInt64(0)!=owner) {
                    Dispose();
                    file=MemoryMappedFile.OpenExisting(@"Local\ViceLink.Menu.2",MemoryMappedFileRights.ReadWrite);
                    box=file.CreateViewAccessor(0,48,MemoryMappedFileAccess.ReadWrite);
                    owner=f.Pid;
                }
                ulong info=box.ReadUInt64(24);
                if(box.ReadUInt64(0)!=owner || unchecked((uint)Environment.TickCount-(uint)(info>>32))>650 ||
                   Math.Abs((long)unchecked((int)((uint)(info>>32)-f.Stamp)))>180) return 0;
                return (uint)info;
            } catch(FileNotFoundException) { Dispose(); }
              catch(UnauthorizedAccessException) { Dispose(); }
              catch(IOException) { Dispose(); }
            return 0;
        }
        public static bool Allowed(Frame f,int command,uint info) {
            return f.Mode=='L' && !f.Menu && f.Hero>0 && f.Hero<=2 &&
                f.Pid!=0 && f.Health>0 && f.Health<=100 && command>=1 && command<=14 &&
                (info & (1u<<(command-1)))!=0 && (command!=4 && command!=5 || f.Driving);
        }
        public byte Begin(Status s, uint info, Frame fresh, Func<bool> canceled) {
            int id=s.Command;
            if(Busy || !s.Linked || s.Role!=s.Data.Hero || !Allowed(s.Data,id,info) ||
               fresh.Hero!=s.Role || fresh.Session!=s.Data.Session || fresh.Pid!=s.Data.Pid || fresh.Driving!=s.Data.Driving ||
               !Allowed(fresh,id,info) || (info>>16)==0 || Snapshot(fresh)!=info ||
               box==null || box.ReadUInt64(8)!=0 || canceled()) return 3;
            uint stamp=unchecked((uint)Environment.TickCount);
            if(stamp==0 || stamp==(uint)(box.ReadUInt64(16)>>32)) return 3;
            var payload=0xa000u | ((uint)s.Role<<8) | (uint)id | (info & 0xffff0000u);
            issued=stamp;
            activeId=id;
            startingContext=info>>16;
            box.Write(40,((ulong)stamp<<32)|stamp);
            box.Write(8,((ulong)stamp<<32) | payload);
            return 0;
        }
        public byte Poll(uint info,bool cancel) {
            if(!Busy || box==null || owner!=box.ReadUInt64(0)) { Cancel(); return 4; }
            ulong answer=box.ReadUInt64(16);
            if((uint)(answer>>32)==issued && (uint)answer>=1 && (uint)answer<=7) {
                Cancel(); return (byte)answer;
            }
            uint now=unchecked((uint)Environment.TickCount);
            if(cancel || (info>>16)!=startingContext || unchecked(now-issued)>(activeId>12?9000u:1900u)) {
                Cancel(); return 4;
            }
            box.Write(40,((ulong)issued<<32)|now);
            return 0;
        }
        public byte Execute(Status s,uint info,Frame fresh,Func<bool> canceled) {
            byte result=Begin(s,info,fresh,canceled);
            while(result==0) {
                Thread.Sleep(25);
                result=Poll(info,canceled());
            }
            return result;
        }
    }
}
