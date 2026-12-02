/*
  DHT11 and ESP32
  ---------------------------------------------
  Connections (DHT11 to Arduino):
    - VCC   -> 5V
    - GND   -> GND
    - DATA  -> Digital Pin 27 (only pin 12 is supported in this code)
    
  Library Dependencies:
    - DHT sensor library by Adafruit
    - Adafruit Unified Sensor library

  This code initializes the DHT11 sensor and reads the temperature,
  displaying it over the Serial Monitor.
*/

#include <DHT.h>
#define DHT_PIN 27        // Connect DHT11 data pin to digital pin 27
#define DHT_TYPE DHT11     // Define sensor type as DHT11

DHT dht(DHT_PIN, DHT_TYPE);  // Create DHT sensor object

float temperatureCelsius, humidity;    // Variable to store temperature in Celsius

// Function to initialize the DHT11 sensor
void myDHT11_initialise() {
  dht.begin();  // Start communication with the sensor
}

// Function to read temperature from DHT11
void myDHT11_read() {
  temperatureCelsius = dht.readTemperature();  // Read temperature in Celsius

  Serial.print("Temperature = ");
  Serial.print(temperatureCelsius);
  Serial.println(" deg C");

  humidity = dht.readHumidity();  // Read temperature in Celsius
  Serial.print("Humidity = ");
  Serial.print(humidity);
  Serial.println(" % RH");
}
