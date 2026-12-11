#include <Wire.h>
#include <math.h>

// HC-SR04 Ultrasonic Sensor pins
const int trigPin = 8; // Trigger pin
const int echoPin = 7; // Echo pin

// MPU6050 I2C address (AD0 connected to GND)
const int MPU_addr = 0x68;

// MPU6050 sensor data variables
int16_t AcX, AcY, AcZ;
int16_t Tmp, GyX, GyY, GyZ;
int minVal = 265;
int maxVal = 402;

// Angle (degrees) and horizontal distance (cm)
double x = 0.0;
double y = 0.0;
double z = 0.0;
double base = 0.0;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize I2C and wake up MPU6050
  Wire.begin();
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x6B);  // PWR_MGMT_1 register
  Wire.write(0);     // Set to 0 to wake up the MPU6050
  Wire.endTransmission(true);

  Serial.println("LBVHMR Initialized (HC-SR04 + MPU6050)");
}

void loop() {
  // HC-SR04 distance measurement (horizontal base distance in cm)
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) {
    Serial.println("Distance: Out of range (no echo)");
    delay(400);
    return;
  }

  base = (duration / 2.0) * 0.0343;

  // MPU6050 angle calculation
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_addr, 14, true);

  if (Wire.available() < 14) {
    Serial.println("MPU6050 read error");
    delay(400);
    return;
  }

  AcX = (int16_t)((Wire.read() << 8) | Wire.read());
  AcY = (int16_t)((Wire.read() << 8) | Wire.read());
  AcZ = (int16_t)((Wire.read() << 8) | Wire.read());
  Tmp = (int16_t)((Wire.read() << 8) | Wire.read());
  GyX = (int16_t)((Wire.read() << 8) | Wire.read());
  GyY = (int16_t)((Wire.read() << 8) | Wire.read());
  GyZ = (int16_t)((Wire.read() << 8) | Wire.read());

  int xAng = map(AcX, minVal, maxVal, -90, 90);
  int yAng = map(AcY, minVal, maxVal, -90, 90);
  int zAng = map(AcZ, minVal, maxVal, -90, 90);

  x = RAD_TO_DEG * (atan2(-yAng, -zAng) + PI);
  y = RAD_TO_DEG * (atan2(-xAng, -zAng) + PI);
  z = RAD_TO_DEG * (atan2(-yAng, -xAng) + PI);

  // Normalize tilt angle into [0, 90] degrees for vertical height calculation
  double elevationDeg = (y > 180.0) ? (360.0 - y) : y;
  if (elevationDeg > 90.0) {
    elevationDeg = 180.0 - elevationDeg;
  }

  if (elevationDeg >= 89.0) {
    Serial.print("Distance: ");
    Serial.print(base, 2);
    Serial.print(" cm, AngleY: ");
    Serial.print(elevationDeg, 2);
    Serial.println(" deg, Height: Out of range (angle >= 89 deg)");
    delay(400);
    return;
  }

  // Calculate height using trigonometric tangent relation
  double angleRadians = elevationDeg * (PI / 180.0);
  double height = base * tan(angleRadians);

  // Print distance, angle, and height
  Serial.print("Distance: ");
  Serial.print(base, 2);
  Serial.print(" cm, AngleY: ");
  Serial.print(elevationDeg, 2);
  Serial.print(" deg, Height: ");
  Serial.print(height, 2);
  Serial.println(" cm");

  delay(400);
}
