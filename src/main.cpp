#include <WiFi.h>
#include "secrets.h"

#define LED_BUILTIN 2

WiFiServer Server(80);

bool blinkActive = false;
unsigned long lastMillis = 0;
const long interval = 500;
bool ledStatus = LOW;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

  Serial.println("\nConnecting to WiFi...");
  
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  Server.begin();
}

void loop() {
  // 1. NON-BLOCKING BLINK LOGIC
  // This runs constantly. If blinkActive is true, it toggles the LED every 500ms.
  if (blinkActive) {
    unsigned long currentMillis = millis();
    if (currentMillis - lastMillis >= interval) {
      lastMillis = currentMillis;
      ledStatus = !ledStatus; // Flip the state
      digitalWrite(LED_BUILTIN, ledStatus);
    }
  } else {
    digitalWrite(LED_BUILTIN, LOW); // Keep LED off if blink is disabled
  }

  // 2. WEB SERVER LOGIC
  WiFiClient client = Server.available();
  if (client) {
    String header = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        header += c;
        if (c == '\n') {
          // If the line is blank, it's the end of the HTTP request
          if (header.endsWith("\r\n\r\n")) {
            
            // Check the request
            if (header.indexOf("GET /H") >= 0) {
              blinkActive = true;  // Start blinking
            } else if (header.indexOf("GET /L") >= 0) {
              blinkActive = false; // Stop blinking
            }

            // Send standard HTTP response header
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type: text/html");
            client.println("Connection: close");
            client.println();
            
            // Web Page HTML
            client.println("<!DOCTYPE html><html>");
            client.println("<head><title>ESP32 Control</title>");
            client.println("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<style>body{font-family:sans-serif; text-align:center;} .btn{padding:20px; font-size:20px; color:white; text-decoration:none; border-radius:5px; display:inline-block; margin:10px;} .on{background:green;} .off{background:red;}</style></head>");
            client.println("<body><h1>ESP32 LED Blink Control</h1>");
            
            if(blinkActive) client.println("<p>Status: <b>BLINKING</b></p>");
            else client.println("<p>Status: <b>OFF</b></p>");

            client.println("<a href=\"/H\" class=\"btn on\">START BLINK</a>");
            client.println("<a href=\"/L\" class=\"btn off\">STOP BLINK</a>");
            client.println("</body></html>");
            break;
          }
        }
      }
    }
    client.stop();
  }
}
