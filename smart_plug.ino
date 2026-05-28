#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32-SMART-PLUG";
const char* password = "12345678";

WebServer server(80);

const int relayPin = 23;  // change if your board uses another pin

String htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>Smart Plug</title>
</head>
<body style="text-align:center;font-family:Arial;">
  <h2>ESP32 Smart Plug Control</h2>

  <button onclick="fetch('/on')">Turn ON</button>
  <button onclick="fetch('/off')">Turn OFF</button>

  <p id="status"></p>

  <script>
    async function checkStatus(){
      let res = await fetch('/status');
      let text = await res.text();
      document.getElementById('status').innerText = text;
    }
    setInterval(checkStatus, 1000);
  </script>
</body>
</html>
)rawliteral";

String relayState = "OFF";

void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handleOn() {
  digitalWrite(relayPin, HIGH);
  relayState = "ON";
  server.send(200, "text/plain", "Relay ON");
}

void handleOff() {
  digitalWrite(relayPin, LOW);
  relayState = "OFF";
  server.send(200, "text/plain", "Relay OFF");
}

void handleStatus() {
  server.send(200, "text/plain", "Relay is " + relayState);
}

void setup() {
  Serial.begin(115200);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW);

  WiFi.softAP(ssid, password);

  Serial.println("Access Point Started");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/status", handleStatus);

  server.begin();
}

void loop() {
  server.handleClient();
}
