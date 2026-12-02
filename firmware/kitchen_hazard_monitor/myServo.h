#include <ESP32Servo.h>

Servo myServo;

int servoPin = 19;

void myServo_initialise()
{
  myServo.attach(servoPin);
}

/*void loop()
{
  // Move to 0 degrees
  myServo.write(0);
  delay(2000);

  // Move to 90 degrees
  myServo.write(90);
  delay(2000);

  // Move to 180 degrees
  myServo.write(180);
  delay(2000);
}*/
