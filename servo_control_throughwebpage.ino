#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>
#define D7 13

const char* ssid = "MOTO";
const char* password = "12345678";

ESP8266WebServer server(80);
Servo myservo;

int pos = 0;

void handleRoot() {
  String html = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>Servo Controller</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      margin: 0;
      padding: 20px;
      background: #f2f2f2;
    }
    h2 {
      color: #333;
    }
    input[type=range] {
      width: 80%;
    }
    .btn {
      padding: 12px 20px;
      margin: 8px;
      border: none;
      background-color: #007BFF;
      color: white;
      font-size: 16px;
      border-radius: 5px;
      cursor: pointer;
    }
    .btn:hover {
      background-color: #0056b3;
    }
    footer {
      margin-top: 30px;
      font-size: 14px;
      color: #777;
    }
  </style>
</head>
<body>
  <h2>ESP8266 Servo Web Controller</h2>
  <p>Servo Position: <span id="val">90</span>°</p>
  <input type="range" min="0" max="200" value="90" id="slider" oninput="updateSlider(this.value)">
  <br><br>
  <button class="btn" onclick="runPattern('loop1')">Loop 0°-220°</button>
  <button class="btn" onclick="runPattern('loop2')">0°-90°-180°</button>
  <button class="btn" onclick="runPattern('loop3')">0°-60°</button>
  <button class="btn" onclick="runPattern('loop4')">0°-60°-90°-120°-200°</button>


<script>
function updateSlider(val) {
  document.getElementById("val").innerText = val;
  fetch("/set?val=" + val);
}

function runPattern(pattern) {
  fetch("/auto?type=" + pattern);
}
</script>
</body>
</html>
)=====";

  server.send(200, "text/html", html);
}

void handleSet() {
  if (server.hasArg("val")) {
    int val = server.arg("val").toInt();
    myservo.write(val);
    server.send(220, "text/plain", "OK");
  }
}

void handleAuto() {
  if (server.hasArg("type")) {
    String type = server.arg("type");

    if (type == "loop1") {
      for (int i = 0; i <= 220; i += 5) {
        myservo.write(i);
        delay(100);
      }
      for (int i = 220; i >= 0; i -= 5) {
        myservo.write(i);
        delay(100);
      }
    } else if (type == "loop2") {
      int angles[] = {0, 90, 180};
      for (int i = 0; i < 3; i++) {
        myservo.write(angles[i]);
        delay(500);
      }
    } else if (type == "loop3") {
      int angles[] = {0, 60};
      for (int i = 0; i < 2; i++) {
        myservo.write(angles[i]);
        delay(500);
      }
    } else if (type == "loop4") {
      int angles[] = {0, 60, 90, 120,180, 200};
      for (int i = 0; i < 6; i++) {
        myservo.write(angles[i]);
        delay(500);
      }
    }

    server.send(200, "text/plain", "Pattern done");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  myservo.attach(D7);

  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }

  Serial.println("");
  Serial.println("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.on("/auto", handleAuto);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}