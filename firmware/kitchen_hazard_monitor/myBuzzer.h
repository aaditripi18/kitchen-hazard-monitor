#define BUZZER_PIN 33

void myBuzzer_initialise() {
  pinMode(BUZZER_PIN, OUTPUT);
}

// Function to control the buzzer based on a string command
void controlBuzzer(String command) {
  if (command.equalsIgnoreCase("On")) { // Check if the command is "On" (case-insensitive)
    digitalWrite(BUZZER_PIN, LOW); // Turn the buzzer ON by setting the pin LOW
    Serial.println("Buzzer turned ON");
  } else if (command.equalsIgnoreCase("Off")) { // Check if the command is "Off" (case-insensitive)
    digitalWrite(BUZZER_PIN, HIGH); // Turn the buzzer OFF by setting the pin HIGH
    Serial.println("Buzzer turned OFF");
  } else {
    Serial.println("Invalid command. Use 'On' or 'Off'.");
  }
}
