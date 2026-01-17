#include "BluetoothSerial.h"

BluetoothSerial BT;

void setup() {
  Serial.begin(115200);   // UART → Leonardo
  BT.begin("ESP32_RECEIVER", true);  // true = клиент

  Serial.println("Connecting to MPU_SENDER...");

  // подключаемся к первой ESP32
  while (!BT.connect("MPU_SENDER")) {
    Serial.println("Retry...");
    delay(500);
  }

  Serial.println("Connected!");
}

void loop() {
  if (BT.available()) {
    String line = BT.readStringUntil('\n');
    Serial.println(line);  // отправляем в Leonardo
  }
}
