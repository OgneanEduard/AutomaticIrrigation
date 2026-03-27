#include <WiFi.h>
#include "control.h"

const char* ssid = "iPhone - Eduard";
const char* pass = "edutzuteiubeste";

WiFiServer server(80);

int sensorPin = 34;
int relayPin = 25;

void setup() {
  Serial.begin(115200);

  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH); // pompa oprită

  WiFi.begin(ssid, pass);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {

  WiFiClient client = server.available();
  if (!client) return;

  while (!client.available()) delay(1);
  String req = client.readStringUntil('\r');
  client.flush();

  // CONTROL POMPA
  if (req.indexOf("/pump?state=1") != -1) {
    digitalWrite(relayPin, LOW);
  }
  if (req.indexOf("/pump?state=0") != -1) {
    digitalWrite(relayPin, HIGH);
  }

  // TRIMITERE SENZOR UMIDITATE
  if (req.indexOf("/moisture") != -1) {
    int value = analogRead(sensorPin);
    int moisture = map(value, 4095, 0, 0, 100);

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/plain");
    client.println();
    client.print(moisture);
    return;
  }

  // PAGINA HTML
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println();
  client.println(webpage);

}
