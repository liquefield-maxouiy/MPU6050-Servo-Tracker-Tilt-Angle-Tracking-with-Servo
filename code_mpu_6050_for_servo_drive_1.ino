#include <Servo.h> // для сервопривода
#include <MPU6050.h> // для датчика
#include <Wire.h> // для общения с датчиками

MPU6050 mpu; // создаем объект библиотеки
Servo srv; // создаем объект библиотеки
Servo srv1;

static float lastAngle = 0;
static float lastAngle1 = 0;

void setup() {
  Serial.begin(9600);

  mpu.initialize();
  Wire.begin(); 

  srv.attach(9); // аналогично
  srv1.attach(10); // объявляем главный пин данных
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz); // читаем данные

  float roll = atan2(ay, az) * 180 / PI; //считаем
  float pitch = atan2(-ax, sqrt(ay*ay + az*az)) * 180 / PI; //считаем

  if (abs(pitch - lastAngle1) > 1.0) {
    int servoAngle1 = map(pitch, -90, 90, 0, 180);
    srv1.write(servoAngle1);
    lastAngle1 = pitch;
  }

  if (abs(roll - lastAngle) > 1.0) {
    int servoAngle = map(roll, -90, 90, 0, 180);
    srv.write(servoAngle);
    lastAngle = roll;
  }
  delay(15);
}

