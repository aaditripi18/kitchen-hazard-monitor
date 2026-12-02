#define GAS_PIN 35
int gasStatus;

void myMQ135_initialise() {
  pinMode(GAS_PIN, INPUT_PULLUP);
}

void myMQ135_read() {
  gasStatus = digitalRead(GAS_PIN);

  if (gasStatus)
  {
    Serial.println("Gas Status = SAFE");
  }
  else
  {
    Serial.println("Gas Status = DANGER");
  }
}
