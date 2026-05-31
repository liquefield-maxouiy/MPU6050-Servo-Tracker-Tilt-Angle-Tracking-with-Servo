# MPU6050-Servo-Tracker-Tilt-Angle-Tracking-with-Servo
The code for controlling the servo using the MPU6050 sensor. It can be supplemented or adapted to suit your needs. The first version.

Hello everyone I am a junior developer from Russia.
This is my first project on GitHub. 
The code was written entirely by me and it may seem clumsy to experienced developers :) 
Don't judge me harshly, I'm just learning. 
I plan to develop this project in the future.

Servo control via MPU6050 sensor. The tilt angle of the board (Roll) is converted to the angle of rotation of the server (0-180°).

Components:
1. Arduino Nano (or Uno)

2. MPU6050 (Accelerometer/gyroscope sensor)

3. SG90/ MG90S / any PWM server

4. Wires (Dad-dad/Mom-dad)

Connection for MPU6050 (I2C):
MPU6050-Arduino
VCC	 -  3.3V
GND  -  GND
SCL	 -  A5
SDA	 -  A4

Servo drive:
Servo          -        Arduino
Brown(GND)      -       GND
Red(VCC)        -       5V
Yellow/Orange(Signal) - 9
Important: If the server is twitching, use an external 5V power supply (batteries), but connect the GND to the Arduino.

Installing Libraries:
1. MPU6050 by Electronic Cats (or any compatible one)
2. Servo (built-in)

How it works:
1. The MPU6050 produces accelerations along the X, Y, and Z axes.
2. The roll angle (Roll) is calculated from ay and az in terms of the arctangent.
4. The angle is converted to a range of 0-180°.
5. If the angle has changed by more than 1°, the server rotates.
6. A delay of 15 ms gives the server time to work out.

Customize to fit your needs:
1. Changing the roll range — adjust the values in map(). Output the real range to Serial.
2. Sensitivity — change 1.0 in the condition abs(roll - lastAngle) > 1.0.
3. Smoothness — increase the delay to 20-30 ms.

Code:
#include <Servo.h>
#include <MPU6050.h>
#include <Wire.h>

MPU6050 mpu;
Servo myServo;

float lastAngle = 0;

void setup() {
  mpu.initialize();
  Wire.begin();
  myServo.attach(9);
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  float roll = atan2(ay, az) * 180 / PI;

  if (abs(roll - lastAngle) > 1.0) {
    int servoAngle = map(roll, -90, 90, 0, 180);
    myServo.write(servoAngle);
    lastAngle = roll;
  }

  delay(15);
}
