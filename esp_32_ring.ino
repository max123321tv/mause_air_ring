#include <Wire.h>
#include <MPU6050_light.h>
#include "BluetoothSerial.h"

BluetoothSerial BT;
MPU6050 mpu(Wire);

void setup() {
  Serial.begin(115200);
  delay(300);

  // ВАЖНО: поставь реальные пины под свою плату/подключение
  Wire.begin(4, 5);              // ESP32 пример
  // Wire.begin(21, 22);          // частый вариант ESP32

  Serial.println("Starting MPU...");
  byte status = mpu.begin();
  Serial.print("MPU status: ");
  Serial.println(status);        // 0 обычно OK

  if (status != 0) {
    Serial.println("MPU init failed. Check wiring/I2C pins/address/power.");
    while (true) delay(1000);
  }

  delay(1000);
  Serial.println("Calibrating offsets (keep sensor still)...");
  mpu.calcOffsets();
  Serial.println("Done.");

  BT.begin("MPU_SENDER");
  Serial.println("Bluetooth started as MPU_SENDER");
}

void loop() {
  mpu.update();

  float angleX = mpu.getAngleX();
  float angleY = mpu.getAngleY();

  angleX = round(angleX * 10) / 10.0;
  angleY = round(angleY * 10) / 10.0;

  // Serial для проверки
  Serial.print(angleX);
  Serial.print(",");
  Serial.println(angleY);

  // Bluetooth
  BT.print(angleX);
  BT.print(",");
  BT.println(angleY);

  delay(20);
}