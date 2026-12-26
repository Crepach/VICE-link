using System;
using System.IO;
using System.Text;
using System.Web.Script.Serialization;
using System.Text.RegularExpressions;

namespace ViceLink {
    // VISE stores the most important vehicle first, independently of saved presets.
    internal sealed class Favorites {
        public string Name { get; private set; }
        public ulong Model { get; private set; }
        readonly string file;
        long checkedAt=-1000;
        public Favorites(string path=null) {
            file=path ?? Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"VISE","favorites.json");
        }
        sealed class Store { public string[] favorites { get;set; } }
        public void Refresh(long now,bool force=false) {
            if(!force && now-checkedAt<750) return;
            checkedAt=now;
            Name=""; Model=0;
            try {
                var info=new FileInfo(file);
                if(!info.Exists || info.Length>1024*1024) return;
                var json=new JavaScriptSerializer {MaxJsonLength=1024*1024, RecursionLimit=20};
                Store store=json.Deserialize<Store>(File.ReadAllText(file));
                if(store==null || store.favorites==null || store.favorites.Length==0) return;
                string item=(store.favorites[0]??"").Trim().ToLowerInvariant();
                if(!Regex.IsMatch(item,@"\A[a-z0-9_][a-z0-9_-]{0,62}\z")) return;
                Name=item;
                Model=ModelKey(item);
            } catch(IOException) {} catch(UnauthorizedAccessException) {}
              catch(ArgumentException) {} catch(InvalidOperationException) {}
              catch(FormatException) {} catch(OverflowException) {}
        }

        // MurmurHash3 x64_128, low word, seed 0. VISE model names are lowercase ASCII.
        static ulong Rotate(ulong x,int n) { return x<<n | x>>(64-n); }
        static ulong Mix(ulong x) {
            x=(x^(x>>33))*0xff51afd7ed558ccdUL;
            x=(x^(x>>33))*0xc4ceb9fe1a85ec53UL;
            return x^(x>>33);
        }
        internal static ulong ModelKey(string name) {
            const ulong a=0x87c37b91114253d5UL,b=0x4cf5ad432745937fUL;
            ulong x=0,y=0;
            byte[] data=Encoding.ASCII.GetBytes(name);
            for(int offset=0;offset<data.Length;offset+=16) {
                int count=Math.Min(16,data.Length-offset);
                ulong lo=0,hi=0;
                for(int n=0;n<count;n++) {
                    if(n<8) lo|=(ulong)data[offset+n]<<(8*n);
                    else hi|=(ulong)data[offset+n]<<(8*(n-8));
                }
                x^=Rotate(lo*a,31)*b;
                if(count==16) x=(Rotate(x,27)+y)*5+0x52dce729;
                y^=Rotate(hi*b,33)*a;
                if(count==16) {
                    y=(Rotate(y,31)+x)*5+0x38495ab5;
                }
            }
            x^=(ulong)data.Length; y^=(ulong)data.Length;
            x+=y; y+=x;
            return Mix(x)+Mix(y);
        }
    }
}
