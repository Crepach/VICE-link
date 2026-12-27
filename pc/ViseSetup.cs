using System;
using System.IO;
using System.Web.Script.Serialization;
using System.Windows.Forms;

namespace ViceLink {
    // Read-only checks. Never load a DLL or replace an existing plugin.
    internal static class ViseSetup {
        internal enum State { Missing, NoPlugins, NoLink, Disabled, Installed }
        internal static State Check(string folder) {
            if(string.IsNullOrEmpty(folder) || !File.Exists(Path.Combine(folder,"vise_core.dll")))
                return State.Missing;
            string plugins=Path.Combine(folder,"plugins");
            if(!Directory.Exists(plugins)) return State.NoPlugins;
            if(File.Exists(Path.Combine(plugins,"ViceLink.asi"))) return State.Installed;
            if(File.Exists(Path.Combine(plugins,".disabled","ViceLink.asi")) ||
               File.Exists(Path.Combine(plugins,"ViceLink.asi.disabled"))) return State.Disabled;
            return State.NoLink;
        }
        internal static string FromConfig(string text) {
            try {
                var data=new JavaScriptSerializer().Deserialize<System.Collections.Generic.Dictionary<string,object>>(text);
                if(data==null || !data.ContainsKey("paths")) return null;
                var paths=data["paths"] as System.Collections.Generic.Dictionary<string,object>;
                if(paths==null || !paths.ContainsKey("larpExe")) return null;
                string exe=paths["larpExe"] as string;
                if(String.IsNullOrEmpty(exe) || exe.Length<4 || !Char.IsLetter(exe[0]) ||
                    exe[1]!=':' || (exe[2]!='\\' && exe[2]!='/')) return null;
                return Path.GetDirectoryName(Path.GetFullPath(exe));
            } catch(ArgumentException) {} catch(InvalidOperationException) {}
              catch(IOException) {} catch(NotSupportedException) {}
            return null;
        }
        internal static string Detect() {
            string root=AppDomain.CurrentDomain.BaseDirectory;
            if(Check(root)!=State.Missing) return root;
            var parent=Directory.GetParent(root.TrimEnd(Path.DirectorySeparatorChar));
            if(parent!=null && Check(parent.FullName)!=State.Missing) return parent.FullName;
            try {
                var config=new FileInfo(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),
                    "app.skuza.vodka","launcher-config.json"));
                if(config.Exists && config.Length<1048576) return FromConfig(File.ReadAllText(config.FullName));
            } catch(IOException) {} catch(UnauthorizedAccessException) {}
            return null;
        }
        internal static void Show(Form owner) {
            string folder=Detect();
            for(;;) {
                State state=Check(folder);
                string msg=state==State.Installed ?
                    Ui.T("Файлы VISE и Vice Link найдены. Загрузите игру и дождитесь режима LIVE.",
                         "VISE and Vice Link files found. Load a save and wait for LIVE.") :
                    state==State.Missing ? Ui.T("Выберите папку игры с установленным VISE (vise_core.dll).",
                        "Select the game folder containing VISE (vise_core.dll).") :
                    state==State.NoPlugins ? Ui.T("Нет папки plugins. Завершите установку VISE.",
                        "The plugins folder is missing. Finish installing VISE.") :
                    state==State.Disabled ? Ui.T("Vice Link отключён. Закройте игру и включите плагин в VISE.",
                        "Vice Link is disabled. Close the game and enable the plugin in VISE.") :
                    Ui.T("Закройте игру и скопируйте ViceLink.asi в папку plugins.",
                         "Close the game and copy ViceLink.asi into the plugins folder.");
                msg+="\n\n"+folder+"\n\n"+Ui.T("Проверить другую папку?","Check another folder?");
                if(MessageBox.Show(owner,msg,"Vice Link   /   VISE",MessageBoxButtons.YesNo,
                    MessageBoxIcon.Information,state==State.Installed?MessageBoxDefaultButton.Button2:MessageBoxDefaultButton.Button1)!=DialogResult.Yes) return;
                using(var dialog=new FolderBrowserDialog { ShowNewFolderButton=false,
                    Description=Ui.T("Папка игры с VISE","Game folder with VISE") }) {
                    if(dialog.ShowDialog(owner)!=DialogResult.OK) return;
                    folder=dialog.SelectedPath;
                }
            }
        }
    }
}
