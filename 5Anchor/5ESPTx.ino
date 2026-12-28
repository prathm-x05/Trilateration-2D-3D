#include <ESP8266WiFi.h>
#include <espnow.h>

// CHANGE THIS FOR EACH BOARD: 1, 2, 3, 4, or 5
const int ANCHOR_ID = 5; 

// Must match the ESP32 receiver structure byte-for-byte
struct __attribute__((packed)) struct_message {
  uint8_t anchorId;
};

struct_message myData;
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

void setup() {
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(1); // Lock to Channel 1

  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);
  
  Serial.print("Anchor ");
  Serial.print(ANCHOR_ID);
  Serial.println(" Initialized and Broadcasting...");
}

void loop() {
  myData.anchorId = (uint8_t)ANCHOR_ID;
  esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
  
  // Small randomized offset (45-55ms) prevents all 5 anchors from colliding mid-air
  delay(45 + (ANCHOR_ID * 2)); 
}