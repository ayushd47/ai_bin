
/**
 * AI BIN - Automated Waste Sorting System
 * Author: Ayush Kaji Dangol
 * Date: March 9, 2026
 * Version: 1.0
 */

#include <Servo.h>

Servo servo1, servo2;
int s1Pos = 90, s2Pos = 90;

void setup() {
  Serial.begin(9600);
  servo1.attach(9);
  servo2.attach(8);
  
  servo1.write(s1Pos);
  servo2.write(s2Pos);
  delay(1000);
  
  Serial.println("AI BIN READY");
  Serial.println("A=Paper, S=Metal, D=Organic, F=Plastic");
}

void moveServos(int pos1, int pos2, int delayTime) {
  if (pos2 != -1) {
    servo2.write(pos2);
    delay(500);
  }
  servo1.write(pos1);
  delay(delayTime);
}

void paper() {
  Serial.println(">>> PAPER");
  moveServos(150, -1, 1000);
  returnToDefault();
}

void metal() {
  Serial.println(">>> METAL");
  moveServos(20, 0, 1000);
  returnToDefault();
}

void organic() {
  Serial.println(">>> ORGANIC");
  moveServos(30, -1, 1000);
  returnToDefault();
}

void plastic() {
  Serial.println(">>> PLASTIC");
  moveServos(30, 180, 1000);
  returnToDefault();
}

void returnToDefault() {
  servo1.write(90);
  delay(500);
  servo2.write(90);
  Serial.println(">>> READY");
  delay(500);
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();
    Serial.print("CMD: ");
    Serial.println(c);
    
    switch(tolower(c)) {
      case 'a': paper(); break;
      case 's': metal(); break;
      case 'd': organic(); break;
      case 'f': plastic(); break;
    }
    
    while(Serial.available()) Serial.read();
  }
}