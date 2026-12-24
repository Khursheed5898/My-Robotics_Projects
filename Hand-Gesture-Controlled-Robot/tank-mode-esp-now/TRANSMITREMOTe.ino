#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>

// Receiver (Car) ESP32 MAC Address: 20:9b:a9:8f:f6:10
uint8_t receiverAddress[] = {0x20, 0x9B, 0xA9, 0x8F, 0xF6, 0x10};

// Must match the Receiver struct_message byte-for-byte
typedef struct struct_message {
  int16_t throttle; // -255 (Full Reverse) to +255 (Full Forward)
  int16_t steering; // -255 (Full Left)    to +255 (Full Right)
} struct_message;

struct_message outgoingData;
esp_now_peer_info_t peerInfo;

const int MPU_ADDR = 0x68;
int16_t rawAcX, rawAcY;
float offsetX = 0, offsetY = 0;
float smoothX = 0, smoothY = 0;

// Smoothing & Sensitivity Tuning
const float ALPHA    = 0.25;   // 0.15 = ultra smooth, 0.40 = snappier response
const int   DEADZONE = 3000;   // Hand resting zone = 0 speed
const int   MAX_TILT = 13500;  // Steep hand tilt = full 255 speed

void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  // Optional: uncomment to monitor packet delivery
  // Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "FAIL");
}

// Reads raw X and Y acceleration from MPU-6050
void readMPU(int16_t &ax, int16_t &ay) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 4, true);

  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
}

// Captures your resting hand position at startup as "Zero"
void calibrateNeutral() {
  Serial.println("Hold hand in neutral resting position... Calibrating...");
  long sumX = 0, sumY = 0;
  const int samples = 50;

  for (int i = 0; i < samples; i++) {
    int16_t ax, ay;
    readMPU(ax, ay);
    sumX += ax;
    sumY += ay;
    delay(10);
  }

  offsetX = sumX / (float)samples;
  offsetY = sumY / (float)samples;
  Serial.println("Calibration Complete!");
}

int16_t mapAxis(float val) {
  if (abs(val) < DEADZONE) return 0;
  int sign = (val > 0) ? 1 : -1;
  float mag = constrain(abs(val), DEADZONE, MAX_TILT);
  return sign * map((long)mag, DEADZONE, MAX_TILT, 0, 255);
}

void setup() {
  Serial.begin(115200);

  // Wake up MPU-6050
  Wire.begin(21, 22);
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  delay(100);

  // Set current hand angle as center (0, 0)
  calibrateNeutral();

  // Initialize ESP-NOW
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add Car peer");
    return;
  }

  Serial.println("Smooth Tank Remote Ready!");
}

void loop() {
  readMPU(rawAcX, rawAcY);

  // Subtract resting neutral offset
  float adjX = rawAcX - offsetX;
  float adjY = rawAcY - offsetY;

  // Low-pass filter to eliminate hand jitter
  smoothX = (ALPHA * adjX) + ((1.0 - ALPHA) * smoothX);
  smoothY = (ALPHA * adjY) + ((1.0 - ALPHA) * smoothY);

  // Map tilt to -255..+255
  outgoingData.throttle = mapAxis(-smoothX); // Tilt forward = +throttle
  outgoingData.steering = mapAxis(smoothY);  // Tilt right   = +steering

  Serial.printf("Throttle: %4d | Steering: %4d\n", outgoingData.throttle, outgoingData.steering);

  esp_now_send(receiverAddress, (uint8_t *)&outgoingData, sizeof(outgoingData));
  delay(25); // 40 Hz smooth control stream
}
