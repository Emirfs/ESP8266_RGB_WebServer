# ESP8266_RGB_WebServer — proje haritasi
Durum: AKTIF
Yigin: Arduino (C++), ESP8266 (NodeMCU 1.0 / ESP-12E), ESP8266WebServer

Yerel Wi-Fi uzerinden tek bir LED'i acip kapatan ve PWM ile parlakligini
ayarlayan mini web sunucusu. Tek dosyalik eskiz; deneme projesi.
Ad "RGB" diyor ama proje **tek (duz) LED** kontrol eder.

## SU AN
Canli dosya: `ESP8266_RGB_WebServer.ino`
Nerede kaldik: <DOLDURULACAK>
Siradaki: - [ ] <DOLDURULACAK>

Dal: `main`. Tek commit (2026-09-03, ilk commit).

## Calistirma
| Komut | Ne yapar |
|---|---|
| Arduino IDE -> `ESP8266_RGB_WebServer.ino` | Eskizi acar |
| Tools -> Board -> NodeMCU 1.0 (ESP-12E Module) | Kart secimi |
| Upload | Karta yukler |
| Serial Monitor, 115200 baud | Karta atanan IP adresini yazar |
| Tarayici -> `http://<IP>` | Kontrol arayuzu (ac/kapat + parlaklik) |

Yuklemeden once eskiz icindeki `ssid` ve `password` sabitleri doldurulur.

## Dosyalar
| Dosya | Is |
|---|---|
| `ESP8266_RGB_WebServer.ino` | Wi-Fi baglantisi, HTTP sunucusu, HTML arayuzu, PWM cikisi |
| `README.md` | Baglanti semasi ve adim adim kurulum |

## Baglanti
| Islev | Pin |
|---|---|
| LED anot (+) | D5 (GPIO14), seri 220-330 ohm direnc |
| LED katot (-) | GND |

Harici LED yoksa kart uzerindeki dahili mavi LED ile de test edilebilir.

## Bagimliliklar
- Arduino IDE + ESP8266 kart destek paketi (boards manager).
- Ek kutuphane gerekmez; `ESP8266WiFi` ve `ESP8266WebServer` kart paketiyle gelir.

## Dikkat
- Wi-Fi bilgileri eskiz icine gomulu; **gercek sifre depoya commit edilmez**.
- Cihaz DHCP ile IP alir; IP degisirse Serial Monitor'den yeniden okunur.
- ESP8266'da `analogWrite` araligi varsayilan 10 bit (0-1023).
