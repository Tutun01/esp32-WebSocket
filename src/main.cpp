#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "T-2_Bojic";
const char* password = "medvode1215";

// Using default port 80
WebServer server(80);

uint8_t LED1pin = 2;
bool LED1status = LOW;

// HTML pages
String HTML_OFF = "<!DOCTYPE html>\
<head>\
<meta charset='UTF-8'>\
<title>ESP32</title>\
</head>\
<body>\
<h1>Hello World</h1>\
<p>LED OFF</p>\
</body>\
</html>";

String HTML_ON = "<!DOCTYPE html>\
<head>\
<meta charset='UTF-8'>\
<title>ESP32</title>\
</head>\
<body>\
<h1>Hello World</h1>\
<p>LED ON</p>\
</body>\
</html>";

String HTML_HOME = "<!DOCTYPE html>\
<head>\
<meta charset='UTF-8'>\
<title>ESP32</title>\
</head>\
<body>\
<h1>Hello World</h1>\
<p>Enter /0 or /1 at the end of the IP address</p>\
</body>\
</html>";

// Handlers
void handle_root() {
  server.send(200, "text/html", HTML_HOME);
}

void handle_led_on() {
  LED1status = HIGH;
  Serial.println("GPIO2 Status: ON");
  server.send(200, "text/html", HTML_ON);
}

void handle_led_off() {
  LED1status = LOW;
  Serial.println("GPIO2 Status: OFF");
  server.send(200, "text/html", HTML_OFF);
}

void handle_not_found() {
  server.send(404, "text/html", "Error: Page not found");
}

void setup() {
  pinMode(LED1pin, OUTPUT);

  Serial.begin(115200);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected to WiFi network");
  Serial.print("ESP32 IP address: ");
  Serial.println(WiFi.localIP());

  // Routes
  server.on("/", handle_root);
  server.on("/0", handle_led_off);
  server.on("/1", handle_led_on);
  server.onNotFound(handle_not_found);

  server.begin();
  Serial.println("HTTP server started. Enter the IP address in your browser.");

  // LED blink on startup
  for (int i = 0; i < 2; i++) {
    digitalWrite(LED1pin, HIGH);
    delay(500);
    digitalWrite(LED1pin, LOW);
    delay(500);
  }
}

void loop() {
  server.handleClient();

  digitalWrite(LED1pin, LED1status ? HIGH : LOW);

  delay(4);
}