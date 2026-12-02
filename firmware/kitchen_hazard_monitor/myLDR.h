#define LDR_PIN 34
int ldrStatus;

void myLDR_initialise() {
  pinMode(LDR_PIN, INPUT);
}

void myLDR_read() {
  ldrStatus = digitalRead(LDR_PIN);

  if (ldrStatus)
  {
    Serial.println("LDR Status = DARK");
  }
  else
  {
    Serial.println("LDR Status = LIGHT");
  }
}
