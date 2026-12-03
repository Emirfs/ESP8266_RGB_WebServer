# ESP8266 LED Web Server

Control a plain LED from any phone or browser on your local Wi-Fi: an **ESP8266** (NodeMCU) serves a small
web page with ON/OFF buttons and a **PWM brightness** slider. Single sketch, no extra libraries.

> Despite the repository name, the project drives a **single (one-colour) LED**, not an RGB LED.

<p align="center">
  <img src="docs/images/web-ui.png" alt="Web page, LED off" width="45%">
  <img src="docs/images/web-ui-on.png" alt="Web page, LED at 70%" width="45%">
</p>

## Features

- **ON / OFF** buttons with instant response.
- **Dimmer**: 0–100 % brightness, mapped to the ESP8266's 10-bit PWM (0–1023).
- **Mobile-friendly** dark UI, the bulb icon glows with the brightness.
- Tiny HTTP API: `GET /setPWM?val=0..1023` (returns `OK`, or `400 Missing parameter`).

## Hardware

| LED leg | NodeMCU pin | GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **Long leg (anode, +)** | **D5** | GPIO14 | use a 220 Ω or 330 Ω series resistor |
| **Short leg (cathode, −)** | **GND** | GND | directly to GND |

*(No external LED? Set `LED_PIN` to `LED_BUILTIN` to test with the on-board blue LED — it is active-low, so the
slider works inverted.)*

## Setup

1. Install the **ESP8266 board package** in the Arduino IDE (Boards Manager → "esp8266").
2. Open `ESP8266_RGB_WebServer.ino`.
3. Enter your Wi-Fi credentials:
   ```cpp
   #define WIFI_SSID     "YOUR_WIFI_SSID"
   #define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
   ```
   Do not commit your real password.
4. **Tools → Board**: *NodeMCU 1.0 (ESP-12E Module)* (or your ESP8266 board).
5. **Upload**.
6. Open the **Serial Monitor** at `115200` baud and wait for `Open: http://<ip>`.
7. Open that address (e.g. `http://192.168.1.45`) in a browser on the same network.

The board gets its IP via DHCP; if it changes, read it again from the Serial Monitor.

## How it works

```mermaid
sequenceDiagram
    participant B as Browser
    participant E as ESP8266 (port 80)
    participant L as LED (GPIO14)
    B->>E: GET /
    E-->>B: HTML + CSS + JS page
    B->>E: GET /setPWM?val=716
    E->>L: analogWrite(14, 716)
    E-->>B: 200 OK
```

## License

[Apache License 2.0](LICENSE) © 2026 Emir Furkan Sarı
