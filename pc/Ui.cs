using System;
using System.IO;
using System.Drawing;
using System.Windows.Forms;

namespace ViceLink {
    internal static class Ui {
        internal static volatile bool English;
        internal static string T(string ru,string en) { return English?en:ru; }
        static readonly string Folder=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"ViceLink");
        static readonly string FileName=Path.Combine(Folder,"language.txt");
        internal static void Load() {
            try {
                string saved=File.Exists(FileName)?File.ReadAllText(FileName).Trim():"";
                if(saved=="ru" || saved=="en") { English=saved=="en"; return; }
            } catch(IOException) {} catch(UnauthorizedAccessException) {}
            Choose(null);
        }
        internal static void Choose(Form owner) {
            using(var window=new Form { Text="Vice Link   /   Язык   ·   Language",ClientSize=new Size(366,104),
                  BackColor=Color.FromArgb(15,19,33),StartPosition=owner==null?FormStartPosition.CenterScreen:FormStartPosition.CenterParent,
                  FormBorderStyle=FormBorderStyle.FixedDialog, MaximizeBox=false, MinimizeBox=false }) {
                for(int i=0;i<2;++i) {
                    var item=new Button { Bounds=new Rectangle(21+i*171,27,153,49), FlatStyle=FlatStyle.Flat,
                        Text=i==0?"Русский":"English", Font=new Font("Segoe UI",11,FontStyle.Bold),
                        BackColor=Color.FromArgb(26,32,51),ForeColor=i==0?Color.FromArgb(99,242,213):Color.FromArgb(255,128,162),
                        DialogResult=i==0?DialogResult.Yes:DialogResult.No };
                    window.Controls.Add(item);
                    if((i==1)==English) window.AcceptButton=item;
                }
                var answer=window.ShowDialog(owner);
                if(answer!=DialogResult.Yes && answer!=DialogResult.No) return;
                English=answer==DialogResult.No;
            }
            try {
                Directory.CreateDirectory(Folder);
                File.WriteAllText(FileName,English?"en":"ru");
            } catch(IOException) { SaveError(owner); } catch(UnauthorizedAccessException) { SaveError(owner); }
        }
        static void SaveError(Form owner) {
            MessageBox.Show(owner,T("Язык доступен до закрытия окна.","Language selection lasts until you close this window."));
        }
        static readonly string[] Ru={"","Лечение","Пополнить броню","Снять розыск","Ремонт","Заправка","Неуязвимость вкл","Неуязвимость выкл",
            "Полдень","Полночь","Ясно","Дождь","Рассвет","К метке","Любимая машина"};
        static readonly string[] En={"","Health","Refill armour","Clear wanted","Repair","Refuel","Invincibility on","Invincibility off",
            "Noon","Midnight","Clear sky","Rain","Sunrise","To waypoint","Top favorite vehicle"};
        public static string ActionName(int id) { return T(Ru[id],En[id]); }
        public static string ActionResult(byte result) {
            return result==1?T("Проверено","Verified"):result==2?T("Передано в VISE","Sent to VISE"):
                result==3?T("Действие отменено","Cancelled"):
                result==5?T("Броня не надета","Equip armour first"):
                result==6?T("Нет безопасной опоры","Unsafe ground"):
                result==7?T("Поставьте метку","Set a waypoint"):T("Нет подтверждения","Unverified");
        }
    }
}
