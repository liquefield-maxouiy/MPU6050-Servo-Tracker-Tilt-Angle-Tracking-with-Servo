# MPU6050-Servo-Tracker-Tilt-Angle-Tracking-with-Servo


The code for controlling two servos using the MPU6050 sensor. Tracks both Roll (left/right tilt) and Pitch (forward/back tilt).
This is an improved version of my first project.

Hello everyone, I am a junior developer from Russia.
This is my first project on GitHub with two servos.
The code was written entirely by me and it may seem clumsy to experienced developers :)
Don't judge me harshly, I'm just learning.
I plan to develop this project in the future.

How it works:
1. Roll (left/right tilt) → first servo (pin 9)
2. Pitch (forward/back tilt) → second servo (pin 10)

Both angles are calculated from MPU6050 accelerometer data and converted to servo angles (0–180°).

Components:
1. Arduino Nano (or Uno)
2. MPU6050 (accelerometer/gyroscope sensor)
3. 2 × SG90 / MG90S / any PWM servo
4. Wires (male-male / male-female)

!Wiring MPU6050 (I2C): 
1.MPU6050	      Arduino
1. VCC	          3.3V
1. GND	          GND
1. SCL	          A5
1. SDA	           A4
!Servo 1 (Roll — left/right tilt)
1. Servo	                Arduino
1. Brown (GND)	          GND
1. Red (VCC)	            5V
1. Yellow/Orange (Signal)	9
!Servo 2 (Pitch — forward/back tilt):
1. Servo	              Arduino
1. Brown (GND)	        GND
1. Red (VCC)	          5V
Yellow/Orange (Signal)	10
Important: If servos are twitching, use an external 5V power supply (batteries), but connect the GND to the Arduino.

Installing Libraries:
1. MPU6050 by Electronic Cats (or any compatible)
2. Servo (built-in)

How it works?:
1. MPU6050 produces accelerations along X, Y, Z axes.
2. Roll angle is calculated from ay and az using arctangent.
3. Pitch angle is calculated from ax, ay, az.
4. Both angles are mapped from -90..90° to servo range 0..180°.
5. If an angle changes by more than 1°, the corresponding servo rotates.
6. 15 ms delay gives servos time to respond.

Customization:
1. Angle range — adjust values in map() (e.g., if your tilt limits are -60..60).
2. Sensitivity — change 1.0 in abs(roll - lastRoll) > 1.0.
3. Smoothness — increase delay(15) to 20–30 ms for slower, smoother movement.

What's next?:
1. Add a third servo for Yaw (rotation around vertical axis) — needs gyro data and complementary filter.
2. Control a camera (pan-tilt platform) or point a laser with hand movements.

License:
1. MIT. Do whatever you want, but keep the author's name.
