#include "config.h"
#include "server.h"
#include "display.h"
#include "clock.h"

WebServer server(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;
bool portalActive = false;

String htmlPage = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">

<style>
* {
  box-sizing: border-box;
  font-family: 'Segoe UI', sans-serif;
}

body {
  margin: 0;
  min-height: 100vh;
  background: linear-gradient(135deg,#0f2027,#203a43,#2c5364);
  display: flex;
  justify-content: center;
  align-items: center;
  color: #fff;
}

/* CARD */
.box {
  width: 90%;
  max-width: 380px;
  padding: 25px;
  border-radius: 20px;
  backdrop-filter: blur(10px);
  background: rgba(255,255,255,0.08);
  box-shadow: 0 8px 25px rgba(0,0,0,0.3);
  text-align: center;
  animation: fadeIn 0.6s ease;
}

/* TITLE */
h3 {
  margin-bottom: 20px;
  font-weight: 600;
  letter-spacing: 1px;
}

/* INPUT */
input {
  width: 100%;
  padding: 12px;
  margin: 8px 0;
  border-radius: 12px;
  border: none;
  outline: none;
  background: rgba(255,255,255,0.15);
  color: white;
  font-size: 14px;
}

input::placeholder {
  color: rgba(255,255,255,0.6);
}

/* BUTTON */
button {
  width: 100%;
  padding: 12px;
  margin-top: 10px;
  border-radius: 12px;
  border: none;
  background: linear-gradient(135deg,#00c6ff,#0072ff);
  color: white;
  font-size: 15px;
  font-weight: 600;
  cursor: pointer;
  transition: 0.2s;
}

button:hover {
  transform: scale(1.03);
  box-shadow: 0 5px 15px rgba(0,198,255,0.4);
}

button:active {
  transform: scale(0.97);
}

/* RESPONSIVE */
@media (max-width: 400px) {
  .box {
    padding: 18px;
  }

  h3 {
    font-size: 18px;
  }
}

/* ANIMATION */
@keyframes fadeIn {
  from {
    opacity: 0;
    transform: translateY(15px);
  }
  to {
    opacity: 1;
    transform: translateY(0);
  }
}
</style>

</head>
<body>

<div class="box">
  <h3>Set Your Time</h3>
  
  <form action="/set">
    <input type="date" name="date" required>
    <input type="time" name="time" step="1" required>
    <button type="submit">SIMPAN</button>
  </form>

</div>

</body>
</html>
)rawliteral";

void startPortal() {
  WiFi.softAPdisconnect(true);
  delay(500);
  WiFi.softAP(ssid, password);

  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());

  // Android
  server.on("/generate_204", []() {
    server.sendHeader("Location", "/", true);
    server.send(302, "text/plain", "");
  });

  // iOS
  server.on("/hotspot-detect.html", []() {
    server.send(200, "text/html", htmlPage);
  });

  // Windows
  server.on("/ncsi.txt", []() {
    server.send(200, "text/plain", "OK");
  });

  server.on("/", []() {
    server.send(200, "text/html", htmlPage);
  });

  server.on("/set", []() {
    String date = server.arg("date");
    String time = server.arg("time");

    if (date.length() && time.length()) {
      int year = date.substring(0,4).toInt();
      int month = date.substring(5,7).toInt();
      int day = date.substring(8,10).toInt();

      int hour = time.substring(0,2).toInt();
      int minute = time.substring(3,5).toInt();
      int second = time.substring(6,8).toInt();

      Rtc.SetDateTime(RtcDateTime(year, month, day, hour, minute, second));

      server.send(200, "text/html", "<h2>TIME SET!</h2>");
    }
  });

  server.onNotFound([]() {
    server.sendHeader("Location", "/", true);
    server.send(302, "text/plain", "");
  });

  server.begin();
  portalActive = true;

  display.clearDisplay();
#if OLED_BIG
  showText("PORTAL ON", 1000, 2);
#else
  showText("PORTAL ON", 1000, 1);
#endif
}

void stopPortal() {
  server.stop();
  dnsServer.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_OFF);

  portalActive = false;

  display.clearDisplay();
#if OLED_BIG
  showText("PORTAL OFF", 1000, 2);
#else
  showText("PORTAL OFF", 1000, 1);
#endif
}

void handleServer() {
  if (portalActive) {
    dnsServer.processNextRequest();
    server.handleClient();
  }
}

bool isPortalActive() {
  return portalActive;
}