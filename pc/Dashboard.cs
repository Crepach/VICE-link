using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Threading;
using System.Windows.Forms;

[assembly: System.Reflection.AssemblyVersion("1.0.0.0")]

namespace ViceLink {
    internal sealed class Dashboard : Form {
        static readonly Color Ink = Color.FromArgb(15, 19, 33);
        static readonly Color Panel = Color.FromArgb(26, 32, 51);
        static readonly Color Quiet = Color.FromArgb(168, 181, 204);
        static readonly Color Mint = Color.FromArgb(99, 242, 213);
        static readonly Color Pink = Color.FromArgb(255, 128, 162);
        static readonly Color Snow = Color.FromArgb(243, 245, 255);
        readonly Link link;
        readonly Button demo;
        readonly System.Windows.Forms.Timer timer;
        readonly float[] history = new float[105];
        char lastMode;

        public Dashboard(Link source) {
            link = source;
            Text = "Vice Link   /   1.0.0";
            DoubleBuffered = true;
            AutoScaleMode = AutoScaleMode.None;
            BackColor = Ink;
            FormBorderStyle = FormBorderStyle.FixedSingle;
            MaximizeBox = false;
            StartPosition = FormStartPosition.CenterScreen;
            ClientSize = new Size(714, 638);
            demo = new Button { FlatStyle = FlatStyle.Flat, BackColor = Panel, ForeColor = Mint,
                Font = new Font("Segoe UI", 14, FontStyle.Bold, GraphicsUnit.Pixel), Cursor = Cursors.Hand,
                Text = Ui.T("Запустить демо","Start demo"), Bounds = new Rectangle(542, 28, 148, 34) };
            demo.FlatAppearance.BorderSize = 1;
            demo.FlatAppearance.BorderColor = Mint;
            demo.Click += delegate {
                link.SetAutomatic(null);
                link.Demo = !link.Demo;
                demo.Text = link.Demo ? Ui.T("Выйти из демо","Exit demo") : Ui.T("Запустить демо","Start demo");
                demo.ForeColor = demo.FlatAppearance.BorderColor = link.Demo ? Pink : Mint;
            };
            Controls.Add(demo);
            var transport = new Button { FlatStyle=FlatStyle.Flat, BackColor=Panel, ForeColor=Snow,
                Font=new Font("Segoe UI",13,GraphicsUnit.Pixel), Cursor=Cursors.Hand, Text=Ui.T("Перейти на Bluetooth","Switch to Bluetooth"),
                Bounds=new Rectangle(498, 504, 176, 34) };
            transport.FlatAppearance.BorderColor=Quiet;
            transport.Click += delegate {
                link.Bluetooth=!link.Bluetooth;
                transport.Text=link.Bluetooth?Ui.T("Перейти на USB","Switch to USB"):Ui.T("Перейти на Bluetooth","Switch to Bluetooth");
            };
            Controls.Add(transport);
            var apply = new Button {FlatStyle=FlatStyle.Flat, BackColor=Panel, ForeColor=Mint,
                Font=new Font("Segoe UI",13,GraphicsUnit.Pixel), Cursor=Cursors.Hand, Text=Ui.T("Перенести в игру","Apply to game"),
                Bounds=new Rectangle(320, 427, 174, 33), Visible=false};
            apply.FlatAppearance.BorderColor=Quiet;
            apply.Click += delegate {
                Status s=link.Latest;
                if(link.Demo || s.Blocked || !Sync.Ready(s)) return;
                var text=Ui.T("Отношения в текущей игре   ","Current relationship   ")+s.Data.Bond+" → "+Sync.Target(s)+
                    Ui.T("\n\nПроверьте, что загружено нужное сохранение. Функция VISE экспериментальная. ","\n\nCheck the loaded save. This VISE feature is experimental. ")+
                    Ui.T("Рекомендуется резервная копия сохранения. Темперамент останется прежним.\n\nПрименить один раз?","Back up your save first. Temperament will stay unchanged.\n\nApply once?");
                if(MessageBox.Show(this,text,Ui.T("Vice Link   /   Отношения","Vice Link   /   Relationship"),MessageBoxButtons.YesNo,
                    MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)==DialogResult.Yes) link.Confirm(s);
            };
            Controls.Add(apply);
            var language = new Button {FlatStyle=FlatStyle.Flat, BackColor=Panel, ForeColor=Snow,
                Font=new Font("Segoe UI",13,GraphicsUnit.Pixel), Cursor=Cursors.Hand, Text="RU  /  EN",
                Bounds=new Rectangle(449,28,84,34)};
            language.FlatAppearance.BorderColor=Quiet;
            language.Click += delegate {
                Ui.Choose(this);
                demo.Text=link.Demo?Ui.T("Выйти из демо","Exit demo"):Ui.T("Запустить демо","Start demo");
                transport.Text=link.Bluetooth?Ui.T("Перейти на USB","Switch to USB"):Ui.T("Перейти на Bluetooth","Switch to Bluetooth");
                apply.Text=Ui.T("Перенести в игру","Apply to game");
                Invalidate();
            };
            Controls.Add(language);
            var setup=new Button { FlatStyle=FlatStyle.Flat, BackColor=Panel, ForeColor=Snow,
                Font=new Font("Segoe UI",13,GraphicsUnit.Pixel), Cursor=Cursors.Hand,
                Text="VISE  ?", Bounds=new Rectangle(358,28,82,34) };
            setup.FlatAppearance.BorderColor=Quiet;
            setup.Click+=delegate { ViseSetup.Show(this); };
            Controls.Add(setup);
            var auto=new Button { FlatStyle=FlatStyle.Flat, BackColor=Panel, ForeColor=Snow,
                Font=new Font("Segoe UI",13,GraphicsUnit.Pixel),Cursor=Cursors.Hand, Bounds=new Rectangle(503,427,171,33) };
            auto.FlatAppearance.BorderColor=Quiet;
            auto.Click+=delegate {
                Status s=link.Latest;
                if(link.Automatic) { link.SetAutomatic(null); return; }
                if(link.Demo || !Sync.ValidSession(s)) {
                    MessageBox.Show(this,Ui.T("Подключите Flipper и загрузите персонажа в игре. Закройте меню VISE. Для переноса нужна активная сессия.",
                        "Connect Flipper and load a character in game. Close VISE. Transfers require a live session."));
                    return;
                }
                if(s.Dispute!=null) {
                    var r=s.Dispute;
                    if(s.Data.Bond!=r.Before && s.Data.Bond!=r.After) {
                        MessageBox.Show(this,Ui.T("Значение отличается от обеих записей. Сверьте сохранение и журнал.",
                            "Value differs from both records. Check the save and log.")); return;
                    }
                    string prompt=r.Before+" → "+r.After+"\n\n"+(s.Data.Bond==r.After?
                        Ui.T("Уже применено к этому сохранению? Баллы спишутся с Flipper без записи в игру.",
                             "Already applied to this save? Deduct the points from Flipper without writing to the game."):
                        Ui.T("Проверили, что операция не была применена? Разрешить повтор вручную?",
                             "Confirmed the transfer was never applied? Allow a manual retry?"));
                    if(MessageBox.Show(this,prompt,Ui.T("Сверка","Review"),MessageBoxButtons.YesNo,
                       MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)==DialogResult.Yes) link.ReviewCurrent(s);
                    return;
                }
                if(s.Blocked) {
                    MessageBox.Show(this,Ui.T("Проверьте журнал синхронизации, запись недоступна.",
                        "Check the sync journal. Transfer unavailable."));
                    return;
                }
                string msg=Ui.T("Сначала проверьте ручной перенос на копии сохранения и загрузите её заново. Перед каждой загрузкой выключайте авто вручную.\n\nВсё сохранилось? Разрешить автоматический перенос накопленных баллов в текущей сессии, в том числе при переподключении Flipper?",
                    "First test a manual transfer on a backup save and reload it. Turn off auto manually before loading any save.\n\nDid the change persist? Allow automatic transfers in this session, including Flipper reconnections?");
                if(MessageBox.Show(this,msg,Ui.T("Автоперенос","Automatic transfer"),MessageBoxButtons.YesNo,
                   MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)==DialogResult.Yes) link.SetAutomatic(s);
            };
            Controls.Add(auto);
            Action refresh=delegate {
                Status s=link.Latest;
                auto.Text=link.Automatic?Ui.T("Выключить авто","Disable auto"):
                    s.Dispute!=null?Ui.T("Сверить операцию","Review transfer"):Ui.T("Включить авто","Enable auto");
                if(!link.Automatic && (link.Demo || !Sync.ValidSession(s))) auto.Text=Ui.T("Авто · только LIVE","Auto · live only");
                auto.ForeColor=auto.FlatAppearance.BorderColor=link.Automatic?Mint:s.Blocked?Pink:Quiet;
                if(link.Demo) auto.Text=Ui.T("Авто · только LIVE","Auto · live only");
                apply.Visible=!link.Automatic && !link.Demo && !s.Blocked && Sync.Ready(s);
            };
            refresh();
            timer = new System.Windows.Forms.Timer { Interval = 200 };
            timer.Tick += delegate {
                var current=link.Latest;
                refresh();
                AddSample(current.Data);
                Invalidate();
            };
            timer.Start();
        }
        internal void AddSample(Frame data) {
            if(lastMode != data.Mode) Array.Clear(history,0,history.Length);
            lastMode = data.Mode;
            Array.Copy(history, 1, history, 0, history.Length-1);
            history[history.Length-1] = data.Active && data.Speed != 1023 ? data.Speed : 0;
        }
        protected override void Dispose(bool disposing) {
            if(disposing && timer != null) timer.Dispose();
            base.Dispose(disposing);
        }
        static void Label(Graphics g, string value, int x, int y, float size, Color color, bool bold=false,int width=0) {
            using(var f = new Font("Segoe UI", size, bold ? FontStyle.Bold : FontStyle.Regular, GraphicsUnit.Pixel))
                TextRenderer.DrawText(g,value??"",f,new Rectangle(x,y,width>0?width:690-x,(int)(size*1.6f)+2),
                    color,TextFormatFlags.NoPadding|TextFormatFlags.NoPrefix|TextFormatFlags.SingleLine|TextFormatFlags.EndEllipsis);
        }
        static void Sunset(Graphics g) {
            using(var brush = new LinearGradientBrush(new Point(23,20), new Point(23,65),
                Color.FromArgb(255,205,122), Pink)) {
                g.FillEllipse(brush, 26, 23, 43, 43);
                using(var pen = new Pen(Ink, 2)) {
                    for(int y=44; y<66; y+=5) g.DrawLine(pen,24,y,72,y);
                }
            }
            using(var pen = new Pen(Mint, 2)) g.DrawLines(pen, new [] {
                new Point(24,60), new Point(38,60), new Point(47,50), new Point(54,57), new Point(63,44), new Point(72,44) });
        }
        static void Card(Graphics g, int x,int y,int w,int h) {
            using(var path=new GraphicsPath()) {
                const int d=20;
                path.AddArc(x,y,d,d,180,90);
                path.AddArc(x+w-d,y,d,d,270,90);
                path.AddArc(x+w-d,y+h-d,d,d,0,90);
                path.AddArc(x,y+h-d,d,d,90,90);
                path.CloseFigure();
                using(var brush=new SolidBrush(Panel)) g.FillPath(brush,path);
            }
        }
        static void Metric(Graphics g, int x, string title, string value, Color color, int level) {
            Card(g,x,215,214,89);
            Label(g,title,x+17,226,14,Quiet);
            Label(g,value,x+16,244,27,color,true);
            using(var bg = new Pen(Color.FromArgb(55,65,87),4)) g.DrawLine(bg,x+17,289,x+197,289);
            if(level > 0) using(var fg = new Pen(color,4)) g.DrawLine(fg,x+17,289,x+17+180*level/100,289);
        }
        protected override void OnPaint(PaintEventArgs e) {
            base.OnPaint(e);
            var g=e.Graphics;
            g.SmoothingMode=SmoothingMode.AntiAlias;
            var s=link.Latest;
            var f=s.Data;
            bool active=f.Active, car=active && f.Driving;
            bool hp=active && f.Health<=100, stars=active && f.Stars<=6, engine=car && f.Engine<=100;
            var color=f.Mode=='D'?Pink:active?Mint:Quiet;
            Sunset(g);
            Label(g,"VICE LINK",84,20,25,Snow,true);
            Label(g,"FLIPPER ZERO    /    1.0",85,53,11,Quiet,true);
            Label(g,f.Mode=='D'?Ui.T("●  ДЕМО","●  DEMO"):active?Ui.T("●  В ИГРЕ","●  LIVE"):Ui.T("○  ОЖИДАНИЕ","○  STANDBY"),227,35,14,color,true);
            Card(g,24,85,666,118);
            string player=!active?Ui.T("Ожидание игры","Waiting for game"):f.Hero==1?Ui.T("Джейсон","Jason"):f.Hero==2?Ui.T("Лусия","Lucia"):Ui.T("Игрок","Player");
            Label(g,player,42,99,23,Snow,true,215);
            Label(g,!active?Ui.T("Проверка через VISE ?","Check setup with VISE ?"):f.Menu?Ui.T("Открыто меню","Menu open"):
                car?Ui.T("В транспорте","In vehicle"):Ui.T("Пешком","On foot"),42,136,14,Quiet,false,217);
            Label(g,Ui.T("Избранное  ·  ","Favorite  ·  ")+(String.IsNullOrEmpty(s.Favorite)?"—":s.Favorite),42,166,13,Quiet,false,214);
            var points=new PointF[history.Length];
            for(int i=0;i<points.Length;i++) points[i]=new PointF(274+2.55f*i,179-70*Math.Min(1f,history[i]/220));
            using(var pen=new Pen(Color.FromArgb(51,62,85),1))
                for(int y=107;y<=179;y+=18) g.DrawLine(pen,274,y,539,y);
            using(var shade=new LinearGradientBrush(new Point(0,104),new Point(0,181),Color.FromArgb(76,color),Color.FromArgb(0,color)))
            using(var path=new GraphicsPath()) {
                path.AddLines(points);
                path.AddLine(539,180,274,180);
                path.CloseFigure();
                g.FillPath(shade,path);
            }
            using(var pen=new Pen(color,2)) g.DrawLines(pen,points);
            Label(g,active && f.Speed!=1023?f.Speed.ToString():"—",576,100,41,color,true);
            Label(g,Ui.T("км/ч","km/h"),579,159,15,Quiet);
            Metric(g,24,Ui.T("Здоровье","Health"),hp?f.Health+"%":"—",hp && f.Health<30?Pink:Mint,hp?f.Health:0);
            Metric(g,250,Ui.T("Розыск","Wanted"),stars?f.Stars+" / 6":"—",Pink,stars?f.Stars*100/6:0);
            Metric(g,476,Ui.T("Двигатель","Engine"),engine?f.Engine+"%":"—",Snow,engine?f.Engine:0);
            Card(g,24,316,666,157);
            string pair=!active?Ui.T("Нет данных из игры","No game data"):new[]{Ui.T("Группа неизвестна","Group unknown"),Ui.T("Порознь","Apart"),Ui.T("Вместе","Together"),"—"}[f.Group];
            if(active && f.Distance!=65535) pair+="   ·   "+f.Distance+Ui.T(" м"," m");
            Label(g,active?f.PartnerName:Ui.T("Напарник","Partner"),42,329,20,Snow,true,210);
            Label(g,pair,42,357,14,Quiet,false,219);
            string temper=new[]{"—",Ui.T("Низкий","Low"),Ui.T("Средний","Medium"),Ui.T("Высокий","High")}[f.Temper];
            Label(g,Ui.T("Отношения в игре","In-game bond"),278,330,14,Quiet);
            Label(g,active && f.Bond<=100?f.Bond+"%":"—",278,351,21,Mint,true);
            Label(g,Ui.T("Темперамент","Temperament"),503,330,14,Quiet);
            Label(g,active?temper:"—",503,351,20,Snow,true);
            using(var line=new Pen(Color.FromArgb(51,62,85))) g.DrawLine(line,42,388,672,388);
            Label(g,s.Hint,42,397,14,s.Blocked?Pink:s.Pending!=0?Mint:Quiet,true,632);
            Label(g,link.Automatic?Ui.T("Автоперенос на сессию","Auto for this session"):Ui.T("Ручной перенос","Manual transfer"),42,434,15,link.Automatic?Mint:Snow,true,269);
            Card(g,24,485,666,91);
            Label(g,s.Usb,42,501,15,s.Linked?Mint:Snow,true,448);
            Label(g,s.Linked?s.Reply:link.Bluetooth?Ui.T("Связь → BLE на Flipper. Добавьте VL-… в Windows","Enable BLE on Flipper. Pair VL-… in Windows"):
                Ui.T("Откройте Vice Link на Flipper. Закройте qFlipper.","Open Vice Link on Flipper. Close qFlipper."),42,546,14,Quiet,false,635);
            Label(g,Ui.T("←  →   Экраны      OK   Меню      ↓   Роль офлайн      ↑   Сигналы      Долго Назад   Выход",
                "←  →   Pages       OK   Menu       ↓   Offline role       ↑   Alerts       Hold Back   Exit"),26,599,13,Quiet,false,663);
        }
    }

    internal static class Program {
        [STAThread]
        static void Main() {
            bool owner;
            using(var single = new Mutex(true, @"Local\ViceLink.Dashboard", out owner)) {
                if(!owner) { MessageBox.Show(Ui.T("Vice Link уже запущен.","Vice Link is already running.")); return; }
                Application.EnableVisualStyles();
                Application.SetCompatibleTextRenderingDefault(false);
                Ui.Load();
                using(var link = new Link())
                using(var ui = new Dashboard(link)) {
                    link.Start();
                    Application.Run(ui);
                }
            }
        }
    }
}
