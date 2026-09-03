/*
 * ====================================================================
 * ESP8266 Web Server - Tekli (Düz) LED Kontrol Projesi
 * ====================================================================
 * 
 * Devre Bağlantısı:
 *   - LED Uzun Bacağı (+) -> D5 (GPIO14)  [220Ω veya 330Ω Direnç ile]
 *   - LED Kısa Bacağı (-)  -> GND
 * 
 * Not: Harici LED yoksa kart üzerindeki dahili LED'i de (LED_BUILTIN / D4)
 *      test için kullanabilirsiniz.
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// --- Wi-Fi Ayarları ---
const char* ssid     = "EV_WIFI_ADI";     // Evdeki Wi-Fi Adınız
const char* password = "EV_WIFI_SIFRESI"; // Evdeki Wi-Fi Şifreniz

// --- Donanım Pin Ayarı ---
const int LED_PIN = 5; // GPIO14 (İsterseniz LED_BUILTIN yapabilirsiniz)

// LED Durumu (0-1023 PWM Parlaklık)
int brightness = 0; // 0 = Kapalı, 1023 = Maksimum Açık

// HTTP Sunucu (Port 80)
ESP8266WebServer server(80);

// Ana Web Sayfası
void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="tr">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP8266 Düz LED Kontrolü</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; }
    body { background: #0f172a; color: #f8fafc; min-height: 100vh; display: flex; flex-direction: column; align-items: center; justify-content: center; padding: 20px; }
    .card { background: #1e293b; border: 1px solid #334155; border-radius: 20px; padding: 30px; max-width: 380px; width: 100%; text-align: center; box-shadow: 0 10px 25px rgba(0,0,0,0.5); }
    h1 { font-size: 1.6rem; margin-bottom: 6px; color: #38bdf8; }
    p.subtitle { font-size: 0.9rem; color: #94a3b8; margin-bottom: 25px; }
    .icon { font-size: 3.5rem; margin-bottom: 20px; transition: all 0.3s ease; }
    .btn-group { display: flex; gap: 12px; margin-bottom: 25px; }
    .btn { flex: 1; padding: 14px; border: none; border-radius: 12px; font-size: 1rem; font-weight: 600; cursor: pointer; transition: all 0.2s ease; }
    .btn-on { background: #22c55e; color: white; }
    .btn-off { background: #ef4444; color: white; }
    .btn:hover { opacity: 0.9; transform: translateY(-2px); }
    .slider-container { text-align: left; margin-bottom: 15px; }
    label { font-size: 0.9rem; color: #cbd5e1; display: block; margin-bottom: 8px; font-weight: 500; }
    input[type="range"] { width: 100%; height: 8px; border-radius: 5px; background: #475569; outline: none; -webkit-appearance: none; }
    input[type="range"]::-webkit-slider-thumb { -webkit-appearance: none; width: 22px; height: 22px; border-radius: 50%; background: #38bdf8; cursor: pointer; box-shadow: 0 0 10px rgba(56,189,248,0.5); }
    .status { font-size: 0.85rem; color: #64748b; margin-top: 15px; }
  </style>
</head>
<body>
  <div class="card">
    <div class="icon" id="ledIcon">💡</div>
    <h1>ESP8266 LED Kontrol</h1>
    <p class="subtitle">Akıllı Ev Projesi</p>
    
    <div class="btn-group">
      <button class="btn btn-on" onclick="setLED(1023)">AÇ</button>
      <button class="btn btn-off" onclick="setLED(0)">KAPAT</button>
    </div>

    <div class="slider-container">
      <label for="dimmer">Parlaklık Ayarı (%<span id="sliderVal">0</span>)</label>
      <input type="range" id="dimmer" min="0" max="100" value="0" oninput="updateSlider(this.value)" onchange="sendPWM(this.value)">
    </div>
    
    <div class="status" id="statusText">Bağlantı Hazır</div>
  </div>

  <script>
    function setLED(val) {
      const pct = Math.round((val / 1023) * 100);
      document.getElementById('dimmer').value = pct;
      document.getElementById('sliderVal').innerText = pct;
      sendValue(val);
    }

    function updateSlider(val) {
      document.getElementById('sliderVal').innerText = val;
    }

    function sendPWM(pct) {
      const pwm = Math.round((pct / 100) * 1023);
      sendValue(pwm);
    }

    function sendValue(val) {
      fetch('/setPWM?val=' + val)
        .then(res => {
          if(res.ok) {
            document.getElementById('statusText').innerText = val > 0 ? `LED Açık (PWM: ${val})` : 'LED Kapalı';
            document.getElementById('ledIcon').style.filter = val > 0 ? `drop-shadow(0 0 ${val/30}px #facc15)` : 'none';
          }
        })
        .catch(() => {
          document.getElementById('statusText').innerText = 'Hata Oluştu!';
        });
    }
  </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

// LED Değer Değiştirme Rotaları
void handleSetPWM() {
  if (server.hasArg("val")) {
    brightness = server.arg("val").toInt();
    brightness = constrain(brightness, 0, 1023);
    analogWrite(LED_PIN, brightness);
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Eksik parametre");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, 0); // Başlangıçta kapalı

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("\n------------------------------------");
  Serial.print("Wi-Fi Baglantisi Kuruluyor: ");
  Serial.println(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi Baglandi!");
  Serial.print("IP Adresiniz: http://");
  Serial.println(WiFi.localIP());
  Serial.println("------------------------------------");

  server.on("/", handleRoot);
  server.on("/setPWM", handleSetPWM);

  server.begin();
  Serial.println("HTTP Sunucu Baslatildi.");
}

void loop() {
  server.handleClient();
}
