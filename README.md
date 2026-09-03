# 💡 ESP8266 Tekli (Düz) LED Web Server Projesi

Bu proje, **ESP8266** kullanarak standart 2 bacaklı tek bir LED'i yerel ağ (Wi-Fi) üzerinden kontrol etmenizi ve parlaklığını (PWM) ayarlamanızı sağlar.

---

## 🛠️ Donanım Bağlantıları

| Standart LED Bacağı | NodeMCU Pini | GPIO | Notlar |
| :--- | :--- | :--- | :--- |
| **Uzun Bacak (Anot / +)** | **D5** | GPIO14 | 220Ω veya 330Ω Direnç takılması önerilir |
| **Kısa Bacak (Katot / -)** | **GND** | GND | Doğrudan GND pinine bağlanır |

*(Harici LED'iniz yoksa test için ESP8266 üzerindeki dahili Mavi LED de kullanılabilir).*

---

## 🚀 Adım Adım Kurulum Rehberi

1. Masaüstündeki `ESP8266_RGB_WebServer` klasörünü açın.
2. `ESP8266_RGB_WebServer.ino` dosyasını **Arduino IDE** ile açın.
3. Koddaki Wi-Fi bilgilerinizi girin:
   ```cpp
   const char* ssid     = "EV_WIFI_ADI";     
   const char* password = "EV_WIFI_SIFRESI"; 
   ```
4. **Tools (Araçlar) -> Board (Kart)** menüsünden kartınızı seçin (Örn: *NodeMCU 1.0 (ESP-12E Module)*).
5. Kodu kartınıza yükleyin (**Upload**).
6. **Serial Monitor** (Seri Port Ekranı) açın ve hızı `115200` baud yapın.
7. Ekranda görünen IP adresini (Örn: `http://192.168.1.45`) tarayıcınızın adres çubuğuna yazın.

---

## 🎨 Özellikler
- ⚡ **Aç / Kapat Butonları:** Anında tepki veren butonlar.
- 🎚️ **Parlaklık Ayarı (Dimmer):** %0 ile %100 arası parlaklık kontrolü.
- 📱 **Mobil Uyumlu Arayüz:** Telefon ve tablet için modern arayüz.
