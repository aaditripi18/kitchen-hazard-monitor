#include "secrets.h"  // copy secrets.example.h to secrets.h
#include "myDHT11.h"
#include "myMQ135.h"
#include "myLDR.h"
#include "myFire.h"
#include "myBuzzer.h"
#include "myRGBLED.h"
#include "myServo.h"
#include "myDCMotor.h"
#include <WiFi.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* serverIP = SERVER_IP;  // the computer running the dashboard
const int serverPort = 8888;
WiFiClient client;
String ledState = "green";
String buzzerState = "off";
String motorState = "off";
int servoAngle = 0;

void connectWiFi()
{
  WiFi.begin(ssid,password);
  Serial.print("Connecting WiFi");
  while(WiFi.status()!=WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.print("Connected IP: ");
  Serial.println(WiFi.localIP());
}

void connectServer()
{
  while(!client.connect(serverIP,serverPort))
  {
    Serial.println("Connecting to server...");
    delay(2000);
  }
  Serial.println("Connected to server");
}


void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  Serial.begin(115200);

  connectWiFi();
  connectServer();

  myDHT11_initialise();
  myMQ135_initialise();
  myLDR_initialise();
  myFire_initialise();
  myBuzzer_initialise();
  myRGBLED_initialise();
  myServo_initialise();
  myDCMotor_initialise();

  setLEDColor("green");
  controlBuzzer("Off");
  myServo.write(0);
  controlMotor("off");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Lab");
  lcd.setCursor(0, 1);
  lcd.print("Hazard System");
  delay(1000);
}

void loop() {
  myDHT11_read();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temperature: ");
  lcd.setCursor(0, 1);
  lcd.print(temperatureCelsius);
  delay(1000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Humidity: ");
  lcd.setCursor(0, 1);
  lcd.print(humidity);
  delay(1000);

  myMQ135_read();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Gas Status: ");
  lcd.setCursor(0, 1);
  if (gasStatus)lcd.println("SAFE      ");
  else lcd.println("DANGER    ");
  delay(1000);

  myLDR_read();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Light Status: ");
  lcd.setCursor(0, 1);
  if (ldrStatus)lcd.println("DARK     ");
  else lcd.println("LIGHT      ");
  delay(1000);

  myFire_read();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Fire Status: ");
  lcd.setCursor(0, 1);
  if (fireStatus)lcd.println("SAFE      ");
  else lcd.println("DANGER    ");
  delay(1000);

  if ((temperatureCelsius < 45) && gasStatus && !ldrStatus && fireStatus)
  {
    controlBuzzer("Off");
    buzzerState = "off";

    setLEDColor("green");
    ledState = "green";

    myServo.write(0);
    servoAngle = 0;

    controlMotor("off");
    motorState = "off";
  }
  else if ((temperatureCelsius >= 45) && (temperatureCelsius < 50))
  {
    controlBuzzer("Off");
    buzzerState = "off";

    setLEDColor("yellow");
    ledState = "yellow";
  }
  else
  {
    controlBuzzer("On");
    buzzerState = "on";

    setLEDColor("red");
    ledState = "red";

    myServo.write(180);
    servoAngle = 180;

    controlMotor("on");
    motorState = "on";
  }

  if (client.connected())
  {
    String packet = "";

    packet += String(temperatureCelsius) + ",";
    packet += String(humidity) + ",";
    packet += String(gasStatus) + ",";
    packet += String(ldrStatus) + ",";
    packet += String(fireStatus) + ",";
    packet += ledState + ",";
    packet += buzzerState + ",";
    packet += motorState + ",";
    packet += String(servoAngle);

    packet += "\n";

    client.print(packet);
  }
  Serial.println("");
}
