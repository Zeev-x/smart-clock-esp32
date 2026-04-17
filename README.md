# ⏰ ESP32 Smart Clock + Sensor + Captive Portal

Proyek ini adalah jam pintar berbasis ESP32 yang dilengkapi dengan:
- RTC (DS1302) untuk waktu real-time
- Sensor BMP280 untuk suhu, tekanan, dan ketinggian
- OLED Display (SSD1306)
- Captive Portal untuk setting waktu via WiFi
- (Opsional) SD Card untuk logging data

---

## ✨ Fitur

- 🕒 Tampilan jam real-time
- 🌡️ Monitoring suhu, tekanan, dan ketinggian
- 📶 WiFi Captive Portal (akses tanpa internet)
- 🖥️ UI web modern untuk setting waktu
- 🔘 Kontrol via tombol:
  - Tekan pendek → tampil sensor
  - Tekan lama → aktif/nonaktif portal
- 📊 Siap untuk logging ke SD Card (extendable)

---

## 🧰 Hardware yang digunakan

- ESP32
- OLED SSD1306 (I2C)
- BMP280
- RTC DS1302
- (Opsional) SD Card Module
- Push Button

---

## 🔌 Wiring (ringkas)

| Module   | ESP32 Pin |
|----------|----------|
| OLED SDA | 21       |
| OLED SCL | 22       |
| BMP SDA  | 21       |
| BMP SCL  | 22       |
| RTC CLK  | 13       |
| RTC DAT  | 12       |
| RTC RST  | 14       |
| Button   | 0        |

---

## ⚙️ Konfigurasi

Edit file `config.h`:

```cpp
#define WIFI_SSID "ESP32 Smart Clock"
#define WIFI_PASSWORD ""

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define SEALEVELPRESSURE_HPA 1013.25
```

## 🌐 Captive Portal
* Tekan tombol > 2 detik
* Hubungkan ke WiFi:
  ```ESP32 Smart Clock```
* Portal akan terbuka otomatis
Jika tidak: ```http://192.168.4.1```

## 🧠 Struktur Project
```cpp
src/
├── main.cpp
├── display.cpp
├── sensor.cpp
├── clock.cpp
├── server.cpp

include/
├── config.h
├── display.h
├── sensor.h
├── clock.h
├── server.h
```

## Author
* [Zeev-x](https://github.com/Zeev-x)
