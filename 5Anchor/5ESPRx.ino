#include <WiFi.h>
#include <esp_now.h>

const int TOTAL_ANCHORS = 5;

// 5-Anchor Coordinates in cm: {X, Y, Z}
const float anchors[5][3] = {
  {0.0, 0.0, 0.0},    // Anchor 1: Front-left floor (Origin)
  {60.0, 0.0, 0.0},   // Anchor 2: Front-right floor
  {0.0, 60.0, 0.0},   // Anchor 3: Back-left floor
  {30.0, 30.0, 30.0}, // Anchor 4: Elevated center tower
  {60.0, 60.0, 0.0}   // Anchor 5: Back-right floor
};

float latestRssi[5] = {-65.0, -65.0, -65.0, -65.0, -65.0};
unsigned long lastRecvTime[5] = {0, 0, 0, 0, 0};

// Path Loss Model Parameters
const float A = -50.0; 
const float n = 2.5;   

float smoothX = 30.0, smoothY = 30.0, smoothZ = 15.0;

struct __attribute__((packed)) struct_message {
  uint8_t anchorId;
};

void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  struct_message packet;
  if (len == sizeof(packet)) {
    memcpy(&packet, incomingData, sizeof(packet));
    
    int id = packet.anchorId;
    int index = -1;

    // Supports 1-indexed (1..5) or 0-indexed (0..4) transmitters safely
    if (id >= 1 && id <= 5) {
      index = id - 1;
    } else if (id >= 0 && id <= 4) {
      index = id;
    }

    if (index >= 0 && index < TOTAL_ANCHORS) {
      int8_t rawRssi = info->rx_ctrl->rssi;
      latestRssi[index] = (0.7 * latestRssi[index]) + (0.3 * (float)rawRssi);
      lastRecvTime[index] = millis();
    }
  }
}

void setup() {
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.channel(1);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("ESP32 5-Anchor Receiver Ready.");
}

void loop() {
  unsigned long now = millis();
  float distances[5];
  
  for (int i = 0; i < TOTAL_ANCHORS; i++) {
    distances[i] = pow(10.0, (A - latestRssi[i]) / (10.0 * n)) * 100.0;
    distances[i] = constrain(distances[i], 5.0, 85.0);
  }

  // Weighted Average Trilateration (Ignores any offline anchor > 1.2s)
  float totalWeight = 0;
  float weightedX = 0, weightedY = 0, weightedZ = 0;

  for (int i = 0; i < TOTAL_ANCHORS; i++) {
    if (now - lastRecvTime[i] < 1200 && lastRecvTime[i] > 0) {
      float weight = 1.0 / (distances[i] * distances[i] + 0.1);
      weightedX += anchors[i][0] * weight;
      weightedY += anchors[i][1] * weight;
      weightedZ += anchors[i][2] * weight;
      totalWeight += weight;
    }
  }

  float targetX = 30.0, targetY = 30.0, targetZ = 15.0;
  if (totalWeight > 0) {
    targetX = weightedX / totalWeight;
    targetY = weightedY / totalWeight;
    targetZ = weightedZ / totalWeight;
  }

  targetX = constrain(targetX, 0.0, 60.0);
  targetY = constrain(targetY, 0.0, 60.0);
  targetZ = constrain(targetZ, 0.0, 30.0);

  smoothX = (0.75 * smoothX) + (0.25 * targetX);
  smoothY = (0.75 * smoothY) + (0.25 * targetY);
  smoothZ = (0.75 * smoothZ) + (0.25 * targetZ);

  // Clean Serial Output
  Serial.print("RSSI [A1:");
  Serial.print((now - lastRecvTime[0] < 1200) ? latestRssi[0] : 0, 0);
  Serial.print(" | A2:");
  Serial.print((now - lastRecvTime[1] < 1200) ? latestRssi[1] : 0, 0);
  Serial.print(" | A3:");
  Serial.print((now - lastRecvTime[2] < 1200) ? latestRssi[2] : 0, 0);
  Serial.print(" | A4:");
  Serial.print((now - lastRecvTime[3] < 1200) ? latestRssi[3] : 0, 0);
  Serial.print(" | A5:");
  Serial.print((now - lastRecvTime[4] < 1200) ? latestRssi[4] : 0, 0);
  Serial.print("]  -->  Position -> X: ");
  Serial.print(smoothX, 1);
  Serial.print(" cm | Y: ");
  Serial.print(smoothY, 1);
  Serial.print(" cm | Z: ");
  Serial.print(smoothZ, 1);
  Serial.println(" cm");

  delay(40);
}