#define FIRE_PIN 32
int fireStatus;

void myFire_initialise() {
  pinMode(FIRE_PIN, INPUT_PULLUP);
}

void myFire_read() {
  fireStatus = digitalRead(FIRE_PIN);

  if (fireStatus)
  {
    Serial.println("Fire Status = SAFE");
  }
  else
  {
    Serial.println("Fire Status = DANGER");
  }
}
