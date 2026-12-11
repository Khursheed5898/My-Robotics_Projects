# LBVHMR Arduino Code (`HC-SR04` + `MPU6050`)

Arduino sketch for **LBVHMR (Laser-Based Vertical Height Measuring Robot)** in [`lbvhmr_height_measurement.ino`](./lbvhmr_height_measurement.ino).

## Working Principle

1. **Horizontal Base Distance (`base`):** The **HC-SR04** ultrasonic sensor measures the horizontal distance from the tripod-mounted head to the target object (`base = (duration / 2.0) * 0.0343` in cm).
2. **Elevation Angle (`AngleY`):** The **MPU6050** IMU (over I2C at `0x68`) measures the pitch/elevation tilt angle as the laser head is aimed at the top of the object.
3. **Vertical Height (`height`):** Height is computed via right-triangle trigonometry:
   $$\text{height} = \text{base} \times \tan(\text{AngleY}_{\text{rad}})$$

## Wiring (Arduino UNO)

| Component | Module Pin | Arduino Pin |
| :--- | :--- | :--- |
| **HC-SR04 Ultrasonic** | `VCC` | `5V` |
| **HC-SR04 Ultrasonic** | `GND` | `GND` |
| **HC-SR04 Ultrasonic** | `TRIG` | `D8` |
| **HC-SR04 Ultrasonic** | `ECHO` | `D7` |
| **MPU6050 IMU** | `VCC` | `5V` (or `3.3V` depending on breakout) |
| **MPU6050 IMU** | `GND` | `GND` |
| **MPU6050 IMU** | `SDA` | `A4` |
| **MPU6050 IMU** | `SCL` | `A5` |

## Serial Monitor Output

Set Arduino Serial Monitor baud rate to **`9600`**. Readings print every `400 ms`:

```text
Distance: 120.45 cm, AngleY: 32.50 deg, Height: 76.74 cm
```
