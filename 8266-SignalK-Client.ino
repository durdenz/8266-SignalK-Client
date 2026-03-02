
#include <ArduinoWebsockets.h>
#include <ESP8266WiFi.h>
#include <ArduinoJson.h>

const char* ssid = "Epiphany"; //Enter SSID
const char* password = "Jeanneau452"; //Enter Password
const char* websockets_server_host = "192.168.8.197"; //Enter server adress
const char* websockets_uri = "/signalk/v1/stream?token=eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJkZXZpY2UiOiJFcGlwaGFueS1BY2Nlc3MiLCJpYXQiOjE3NzE3OTkxODEsImV4cCI6MTgwMzM1Njc4MX0.0lziZtB0hHDbDuZLCByQzx-SBynZthQJnu7mpJAYuns&subscribe=all";
const uint16_t websockets_server_port = 3000; // Enter server port

// Allocate the JSON document
JsonDocument doc;

// Setup output JSON string storage
char output[256];

using namespace websockets;

WebsocketsClient client;
void setup() {
    Serial.begin(9600);

    // Connect to wifi
    WiFi.begin(ssid, password);

    // Wait some time to connect to wifi
    for(int i = 0; i < 10 && WiFi.status() != WL_CONNECTED; i++) {
        Serial.print(".");
        delay(1000);
    }

    // Check if connected to wifi
    if(WiFi.status() != WL_CONNECTED) {
        Serial.println("Failed to Connect to WiFi!");
        return;
    }

    Serial.println("Connected to Wifi, Connecting to server.");
    // try to connect to Websockets server
    bool connected = client.connect(websockets_server_host, websockets_server_port, websockets_uri);
    if(connected) {
        Serial.println("Connected to WebSocket Server!");
    } else {
        Serial.println("WebSocket Connection Failed!");
        return;
    }
    
    // run callback when messages are received
    client.onMessage([&](WebsocketsMessage message) {
        // Serial.print("Got Message: ");
        // Serial.println(message.data());
    });
}

void loop() {
    delay(500);
    client.ping();

    // let the websockets client check for incoming messages
    if(client.available()) {
        client.poll();
    } else {
        Serial.printf("Websocket Disconnected\n");
        if (client.connect(websockets_server_host, websockets_server_port, websockets_uri)) {
            Serial.println("ReConnected to WebSocket Server!");
        } else {
            Serial.println("WebSocket Connection Failed!");
            return;
        }
    }

    UpdateJSON();

    // Debug - Print JSON Object to Serial Monitor
    // Serial.println("Prettified JSON:");
    // serializeJsonPretty(doc, Serial);
    // Serial.println();

    // Send Updated Document to SignalK Server
    serializeJson(doc, output);
    // Serial.println(output);
    client.send(output);
}

void UpdateJSON() {
    int value = rand() % (200 - 1 + 1) + 1;
    // int value = 42;

  JsonArray updates = doc.createNestedArray("updates");
  JsonObject container = updates.createNestedObject();
  JsonObject source = container.createNestedObject("source");
  source["src"] = "TestSensor";
  JsonArray values = container.createNestedArray("values");
  JsonObject item = values.createNestedObject();
  item["path"] = "testsensor.temp";
  item["value"] = value;
}