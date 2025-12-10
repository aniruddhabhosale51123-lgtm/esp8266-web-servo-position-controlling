#include <ESP8266WiFi.h>

WiFiClient client;
WiFiServer server(80);

void setup() {
  Serial.begin(9600);

  WiFi.begin("MOTO", "12345678");
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(250);
  }

  Serial.println();
  Serial.println("NODEMCU CONNECTED");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
  Serial.println("Server Started");

  pinMode(BUILTIN_LED, OUTPUT);
}

void loop() {
  client = server.available();

  if (client ==1) {
    Serial.println("Client Connected");

    String request = client.readStringUntil('\n');
    Serial.println(request);
    request tri

  }}
