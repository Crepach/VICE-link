using System;
using System.IO;
using System.Threading;
using System.Diagnostics;
using Windows.Devices.Bluetooth;
using Windows.Devices.Bluetooth.GenericAttributeProfile;
using Windows.Devices.Enumeration;
using System.Runtime.InteropServices.WindowsRuntime;

namespace ViceLink {
    internal static class Wire {
        internal static byte Crc(byte[] bytes) {
            byte crc=0;
            for(int i=0;i<19;++i) {
                crc^=bytes[i];
                for(int bit=0;bit<8;++bit) crc=(byte)((crc<<1)^((crc&128)!=0?7:0));
            }
            return crc;
        }
        internal static byte[] Send(Frame f, byte sequence, uint receipt, short points, uint capabilities=0, byte result=0, bool changed=false) {
            byte[] data=new byte[20];
            data[0]=4; data[1]=sequence; data[2]=(byte)f.Mode;
            BitConverter.GetBytes(f.Bits).CopyTo(data,3);
            BitConverter.GetBytes(f.Social).CopyTo(data,7);
            if(f.Mode=='L') {
                BitConverter.GetBytes(receipt).CopyTo(data,11);
                BitConverter.GetBytes(points).CopyTo(data,15);
                // 0.8 extension only in the unused settlement field without a receipt.
                if(receipt==0 && points==0 && (capabilities&0x3000u)!=0) {
                    data[15]=(byte)((capabilities>>12)&3); data[16]=0xA8;
                }
                data[17]=(byte)capabilities;
                data[18]=(byte)(((capabilities>>8)&15) | ((uint)result<<4) | (changed?128u:0u));
            }
            data[19]=Crc(data);
            return data;
        }
        internal static string Hex(byte[] data) { return BitConverter.ToString(data).Replace("-",""); }
        internal static byte[] Parse(string line) {
            int start=line.IndexOf("VL4/",StringComparison.Ordinal);
            if(start<0 || line.Length!=start+44) return null;
            byte[] data=new byte[20];
            for(int i=0;i<20;i++) {
                if(!byte.TryParse(line.Substring(start+4+2*i,2),System.Globalization.NumberStyles.AllowHexSpecifier,
                                  null,out data[i])) return null;
            }
            return data;
        }
        internal static bool Read(byte[] data, byte[] request, Status s) {
            if(data==null || data.Length!=20 || data[0]!=4 || data[1]!=request[1] ||
               data[18]!=request[2] || data[19]!=Crc(data) || data[2]>2 || (data[3]>15 && (data[3]<129 || data[3]>142)) ||
               data[16]>100 || data[17]>1) return false;
            for(int i=4;i<10;i++) if(data[i]>100) return false;
            int delta=BitConverter.ToInt16(data,10);
            if(Math.Abs(delta)>400) return false;
            uint token=BitConverter.ToUInt32(data,12);
            if(request[2]=='D' && (token!=0 || delta!=0)) return false;
            s.Token=token;
            s.Pending=delta;
            s.Role=data[2];
            if(data[3]>=129) {
                int command=data[3]&127;
                uint offered=(uint)request[17] | ((uint)(request[18]&15)<<8);
                if(request[16]==0xA8 && BitConverter.ToUInt32(request,11)==0) offered|=(uint)(request[15]&3)<<12;
                if(request[2]!='L' || (request[18]&128)!=0 || s.Role!=s.Data.Hero ||
                   !MenuChannel.Allowed(s.Data,command,offered)) return false;
                s.Command=command;
            }
            string partner=s.Role==1?Ui.T("Лусия","Lucia"):Ui.T("Джейсон","Jason");
            s.Reply=s.Role==0?Ui.T("Выберите свою роль на Flipper","Choose your role on Flipper"):
                partner+Ui.T("   ·   Настроение ","   ·   Mood ")+data[4]+Ui.T("    Доверие ","    Trust ")+data[5]+Ui.T("    Любовь ","    Love ")+data[6]+Ui.T("    Энергия ","    Energy ")+data[9];
            s.Hint=data[17]!=0?Ui.T("Ошибка сохранения на SD. Проверьте карту","SD card write failed. Check the card"):
                   request[2]=='D'?Ui.T("Демо • изменения остаются в тестовом профиле","Demo • changes only affect the test profile"):
                   token==0?Ui.T("Сохранение на Flipper…","Saving on Flipper…"):
                   Ui.T("Связь пары ","Pair bond ")+data[16]+Ui.T(" / 100     ·     Накоплено "," / 100     ·     Pending ")+(delta/2.0).ToString("+0.#;-0.#;0")+
                   (s.Data.Mode=='L' && s.Data.Bond<=100 && Math.Abs(delta)>=2 ?
                     Ui.T("     ·     Прогноз ","     ·     Preview ")+Math.Max(0,Math.Min(100,s.Data.Bond+delta/2))+"%" : "");
            return true;
        }
    }

    internal sealed class BleLink : IDisposable {
        BluetoothLEDevice device;
        GattDeviceService service;
        GattCharacteristic input,output;
        internal string Name { get { return device.Name; } }
        static Guid Id(int n) { return new Guid("650ca4"+n.ToString("x2")+"-8bf1-44db-b944-750bad3310a3"); }
        static T Wait<T>(Windows.Foundation.IAsyncOperation<T> operation) {
            var task=operation.AsTask();
            if(!task.Wait(5000)) { operation.Cancel(); throw new TimeoutException(); }
            return task.Result;
        }
        internal void Open() {
            if(Wait(BluetoothAdapter.GetDefaultAsync())==null) throw new IOException(Ui.T("Нет Bluetooth-адаптера","No Bluetooth adapter"));
            var list=Wait(DeviceInformation.FindAllAsync(BluetoothLEDevice.GetDeviceSelectorFromPairingState(true)));
            DeviceInformation selected=null;
            foreach(var info in list) {
                if(info.Name==null || !System.Text.RegularExpressions.Regex.IsMatch(info.Name,@"^VL-[A-F0-9]{2}$")) continue;
                if(selected!=null) throw new IOException(Ui.T("Несколько VL-устройств в Windows","Multiple paired VL devices"));
                selected=info;
            }
            if(selected==null) throw new IOException(Ui.T("Свяжите VL-… в настройках Bluetooth Windows","Pair VL-… in Windows Bluetooth settings"));
            device=Wait(BluetoothLEDevice.FromIdAsync(selected.Id));
            if(device==null) throw new IOException(Ui.T("Нет доступа к Bluetooth LE","Bluetooth LE unavailable"));
            var services=Wait(device.GetGattServicesForUuidAsync(Id(16),BluetoothCacheMode.Uncached));
            if(services.Status!=GattCommunicationStatus.Success || services.Services.Count!=1)
                throw new IOException(Ui.T("Включите BLE в настройках связи","Enable BLE under Settings → Link"));
            service=services.Services[0];
            var chars=Wait(service.GetCharacteristicsAsync(BluetoothCacheMode.Uncached));
            foreach(var ch in chars.Characteristics) {
                if(ch.Uuid==Id(17)) input=ch;
                if(ch.Uuid==Id(18)) output=ch;
            }
            if(input==null || output==null) throw new IOException(Ui.T("Проверьте версию Vice Link на Flipper","Check the Vice Link version on Flipper"));
        }
        internal bool Exchange(byte[] data,Status s) {
            var status=Wait(input.WriteValueAsync(data.AsBuffer(),GattWriteOption.WriteWithResponse));
            if(status!=GattCommunicationStatus.Success) throw new IOException(Ui.T("Ошибка отправки BLE","BLE write failed"));
            var sw=Stopwatch.StartNew();
            do {
                Thread.Sleep(45);
                var result=Wait(output.ReadValueAsync(BluetoothCacheMode.Uncached));
                if(result.Status!=GattCommunicationStatus.Success) throw new IOException(Ui.T("Ошибка чтения BLE","BLE read failed"));
                if(Wire.Read(result.Value.ToArray(),data,s)) return true;
            } while(sw.ElapsedMilliseconds<1200);
            throw new TimeoutException();
        }
        public void Dispose() {
            if(service!=null) service.Dispose();
            if(device!=null) device.Dispose();
        }
    }
}
