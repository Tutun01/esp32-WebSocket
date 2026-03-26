#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

const char* ssid = "T-2_Bojic";
const char* password = "medvode1215"; 

WebServer server(80);

WebSocketsServer webSocket = WebSocketsServer(81);

uint8_t LED1pin = 2;
bool LED1status = LOW;

const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
    <html lang="en">
    <head>
        <meta charset="UTF-8">
        <style>
            body {
                font-family: Arial, sans-serif;
                background: #0f172a;
                color: #f1f5f9;
                text-align: center;
                margin-top: 100px;
            }

            h1 {
                font-size: 32px;
                margin-bottom: 40px;
                color: #38bdf8;
                letter-spacing: 1px;
            }

            .gumb {
                padding: 15px 30px;
                margin: 10px;
                font-size: 18px;
                border: none;
                border-radius: 10px;
                cursor: pointer;
                transition: 0.3s ease;
                font-weight: bold;
            }

            
            .gumb:first-of-type {
                background: #22c55e;
                color: white;
            }

            .gumb:first-of-type:hover {
                background: #16a34a;
                transform: scale(1.05);
            }

           
            .gumb:last-of-type {
                background: #ef4444;
                color: white;
            }

            .gumb:last-of-type:hover {
                background: #dc2626;
                transform: scale(1.05);
            }
        </style>
    </head>
    <body>
        
        <h1>Primer delovanja ESP32 z WebSocket-om</h1>
        <button class="gumb" onclick="ledOn()">Prižgi LED</button>
        <button class="gumb" onclick="ledOff()">Ugasni LED</button>

  <script>
    let povezava;

    function connectWebSocket(){
        povezava = new WebSocket("ws://192.168.64.109:81/");

        povezava.onopen = function() {
            console.log("WebSocket povezan");
        };

        povezava.onclose = function() {
            console.log("WebSocket zatvoren - reconnect...");
            setTimeout(connectWebSocket, 2000);
        };

        povezava.onerror = function(error){
            console.log("Greška:", error);
        };
    }

    connectWebSocket();

    function ledOn(){
    if(povezava.readyState === WebSocket.OPEN){
        povezava.send("1");
    } else {
        console.log("WebSocket nije spreman");
    }
    }

    function ledOff(){
        if(povezava.readyState === WebSocket.OPEN){
            povezava.send("0");
        } else {
            console.log("WebSocket nije spreman");
        }
    }
  </script>
</body>
</html>
)rawliteral";

void handle_root(){
  server.send(200, "text/html", HTML);
}

void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length){
  switch (type)
  {
  case WStype_DISCONNECTED:
    {
      Serial.printf("[%u] Klient odklopljen!\n", num);
    }
    break;

  case WStype_CONNECTED:
    {
      IPAddress ip = webSocket.remoteIP(num);
      Serial.printf("[%u] Vzpostavljena WebSocket povezava iz IP naslova!\n", num);
      Serial.println(ip.toString());
    }
    break;    
  
  case WStype_TEXT:
    {
      Serial.printf("[%u] Besedilo sporočila: %s\n", num, payload);
      String besedilo = String((char) payload[0]);

      if(besedilo == "1"){
        digitalWrite(LED1pin, 1);
      }
      if(besedilo == "0"){
        digitalWrite(LED1pin, 0);
      }

    }

  default:
    break;
  }
}

void setup() {

  Serial.begin(115200);

  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.println("Povezovanje na WiFi omrežje v teku...");
  }

  Serial.println("Povezava z WiFi omrežjem je vzpostavljena.");
  Serial.print("IP naslov modula = ");
  Serial.println(WiFi.localIP());

  server.on("/", handle_root);
  server.begin();
  Serial.println("HTTP strežnik je zagnan, vpišite IP naslov v brskalnik, npr. http://192.168.1.170/ http in ne https.");

  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);

  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);
  delay(750);
  digitalWrite(2, LOW);
  delay(750);
  digitalWrite(2, HIGH);
  delay(750);
  digitalWrite(2, LOW);
  delay(750);
}

void loop() {
  server.handleClient();
  webSocket.loop();
}