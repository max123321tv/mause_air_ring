#include <Mouse.h>

void setup() {
  Serial.begin(115200);
  Serial1.begin(115200);
  Mouse.begin();

  Serial.println("LEONARDO ANGLE MOUSE START");
}

void loop() {
  if (Serial1.available()) {
    String line = Serial1.readStringUntil('\n');

    float angleX, angleY;

    if (sscanf(line.c_str(), "%f,%f", &angleX, &angleY) == 2) {

      // мёртвая зона
      if (abs(angleX) < 1) angleX = 0;
      if (abs(angleY) < 1) angleY = 0;

      // движение мыши
      float dx = angleX * 0.5;   // влево/вправо
      float dy = -angleY * 0.5;  // вперёд/назад

      Serial.println("Angle X/Y =");
      Serial.println(angleX);
      Serial.println(angleY);
      Serial.println("Direcshon X/Y =");
      Serial.println(dx);
      Serial.println(dy);


      Mouse.move(dx, dy);

    }
  }
}
