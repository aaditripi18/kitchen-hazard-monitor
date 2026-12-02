// Define RGB LED Pins
const int redPin = 19;
const int greenPin = 5;
const int yellowPin = 18;

void myRGBLED_initialise() {
  
  // Set pins as outputs
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  
}

// Function to switch LED based on color name
void setLEDColor(String color) {
  color.toLowerCase(); // Ensure input is case-insensitive
  Serial.println("Setting color " + color );

  if (color == "red") {
    digitalWrite(redPin, 1);
    digitalWrite(greenPin, 0);
    digitalWrite(yellowPin, 0);
  } 
  else if (color == "yellow") {
    digitalWrite(redPin, 0);
    digitalWrite(greenPin, 0);
    digitalWrite(yellowPin, 1);
  } 
  else if (color == "green") {
    digitalWrite(redPin, 0);
    digitalWrite(greenPin, 1);
    digitalWrite(yellowPin, 0);
  } 
  else {
    // Turn OFF for unknown inputs
    digitalWrite(redPin, 0);
    digitalWrite(greenPin, 0);
    digitalWrite(yellowPin, 0);
  }
}
