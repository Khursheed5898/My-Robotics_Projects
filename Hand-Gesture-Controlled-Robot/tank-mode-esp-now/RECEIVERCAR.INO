#include <esp_now.h>
#include <WiFi.h>

// L298N Motor Driver Pins (Keep ENA and ENB jumpers REMOVED)
const int ENA = 14; // Left Motors Speed (PWM)
const int IN1 = 27; // Left Motors Direction A
const int IN2 = 26; // Left Motors Direction B

const int ENB = 32; // Right Motors Speed (PWM)
const int IN3 = 25; // Right Motors Direction A
const int IN4 = 33; // Right Motors Direction B

// PWM Settings (ESP32 Core v3.x)
const int PWM_FREQ = 1000;
const int PWM_RES  = 8; // 0 to 255

// Tuning parameters for smooth motion & speed limits
const int MIN_PWM   = 115; // Minimum PWM to overcome BO motor + L298N stall
const int MAX_PWM   = 200; // Maximum top speed cap (set between MIN_PWM and 255)
const int RAMP_STEP = 18;  // Max speed change per 15ms cycle (smooth acceleration)

typedef struct struct_message {
  int16_t throttle; // -255 to +255
  int16_t steering; // -255 to +255
} struct_message;

volatile int16_t targetThrottle = 0;
volatile int16_t targetSteering = 0;
volatile unsigned long lastRecvTime = 0;

int currentLeftPWM  = 0;
int currentRightPWM = 0;

void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len == sizeof(struct_message)) {
    struct_message incoming;
    memcpy(&incoming, data, sizeof(incoming));
    targetThrottle = constrain(incoming.throttle, -255, 255);
    targetSteering = constrain(incoming.steering, -255, 255);
    lastRecvTime = millis();
  }
}

// Scales 1..255 into MIN_PWM..MAX_PWM so full hand tilt reaches MAX_PWM smoothly
int applyDeadband(int val) {
  if (val == 0) return 0;
  int sign = (val > 0) ? 1 : -1;
  int safeMax = constrain(MAX_PWM, MIN_PWM, 255);
  int mag  = map(abs(val), 1, 255, MIN_PWM, safeMax);
  return sign * mag;
}

// Smoothly steps current PWM toward target PWM
int rampSpeed(int current, int target) {
  if (current < target) return min(current + RAMP_STEP, target);
  if (current > target) return max(current - RAMP_STEP, target);
  return current;
}

void driveMotorChannel(int inA, int inB, int enPin, int speedVal) {
  if (speedVal > 0) {
    digitalWrite(inA, HIGH);
    digitalWrite(inB, LOW);
    ledcWrite(enPin, speedVal);
  } else if (speedVal < 0) {
    digitalWrite(inA, LOW);
    digitalWrite(inB, HIGH);
    ledcWrite(enPin, abs(speedVal));
  } else {
    digitalWrite(inA, LOW);
    digitalWrite(inB, LOW);
    ledcWrite(enPin, 0);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  ledcAttach(ENA, PWM_FREQ, PWM_RES);
  ledcAttach(ENB, PWM_FREQ, PWM_RES);

  driveMotorChannel(IN1, IN2, ENA, 0);
  driveMotorChannel(IN3, IN4, ENB, 0);

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("Smooth Tank Car Receiver Ready!");
}

void loop() {
  int16_t thr = targetThrottle;
  int16_t str = targetSteering;

  // Fail-safe: smoothly bring car to a halt if signal lost > 400ms
  if (millis() - lastRecvTime > 400) {
    thr = 0;
    str = 0;
  }

  // Differential Tank Mixing
  int rawLeft  = constrain(thr + str, -255, 255);
  int rawRight = constrain(thr - str, -255, 255);

  int desiredLeft  = applyDeadband(rawLeft);
  int desiredRight = applyDeadband(rawRight);

  // Smooth acceleration & braking
  currentLeftPWM  = rampSpeed(currentLeftPWM, desiredLeft);
  currentRightPWM = rampSpeed(currentRightPWM, desiredRight);

  driveMotorChannel(IN1, IN2, ENA, currentLeftPWM);
  driveMotorChannel(IN3, IN4, ENB, currentRightPWM);

  delay(15); // ~66 Hz motor control loop
}
