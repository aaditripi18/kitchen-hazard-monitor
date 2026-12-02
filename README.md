# Kitchen Hazard Monitor

An ESP32 system that watches for heat, gas, flame and darkness. When it detects a
hazard, it sounds an alarm and turns on a motor and servo.

This is the prototype firmware for a published Indian patent application:

> **Integrated multi-sensor kitchen hazard monitoring and automated control system**
> Application No. 202641067214. Applicant: Vellore Institute of Technology.
> Inventors: Parthiban K, Annanya Ashesh, Aaditya Tripathi, Goureesankar S Nair.

## What is in this repository

This is the recovered ESP32 firmware. The only change is that the Wi-Fi name, password
and server address now come from `secrets.h`, which Git ignores.

The original dashboard was lost with an old laptop, so it isn't included. The portfolio
site has a new browser simulation that uses the same rules and data format.

## Hardware

| Part | ESP32 pin | Purpose |
|---|---|---|
| DHT11 | 27 | Temperature and humidity |
| MQ-135, digital output | 35 | Gas (0 = danger) |
| Flame sensor | 32 | Flame (0 = danger) |
| Light sensor module | 34 | Light level (1 = dark) |
| Buzzer | 33 | Alarm, on when the pin is low |
| DC motor driver | 23 | Automatic response |
| Servo | 19 | Moves from 0° to 180° |
| Status lights | 19 red, 18 yellow, 5 green | Current state |
| 16×2 I²C LCD | address 0x27 | Local readings |

## How it decides

The firmware checks these rules in order:

| Condition | State | What happens |
|---|---|---|
| Below 45 °C, no gas or flame, not dark | Safe | Green light; buzzer and motor off; servo at 0° |
| 45 °C or above, but below 50 °C | Warning | Yellow light, buzzer off; motor and servo don't change |
| Anything else | Alarm | Red light, buzzer and motor on; servo at 180° |

After each cycle, the board sends one line over TCP port 8888:

```
temperature,humidity,gas,light,flame,led,buzzer,motor,servo
28.00,55.00,1,0,1,green,off,off,0
```

## Known issues

These come from reading the code. They haven't been fixed or tested on the board.

1. **The warning can hide a hazard.** From 45 °C up to 50 °C, the temperature rule runs
   before gas, flame and darkness are checked. A gas leak at 47 °C only turns on the
   yellow light. Those hazards should be checked first. The portfolio simulation
   includes this corrected rule.
2. **Pin 19 is used twice**, by the servo and the red light. One needs to move to
   another pin, in both the wiring and the code.
3. **Networking can stop the monitor.** The board waits for Wi-Fi and the server before
   it starts checking for hazards. If the server disconnects later, it doesn't reconnect.
4. **Responses can be delayed.** Each cycle includes 5 seconds of LCD delays before the
   firmware makes a decision.

## Run it

1. Install the ESP32 board package in the Arduino IDE.
2. Install the DHT sensor library, Adafruit Unified Sensor, ESP32Servo and
   LiquidCrystal I2C.
3. In `firmware/kitchen_hazard_monitor`, copy `secrets.example.h` to `secrets.h` and
   fill it in.
4. Open `kitchen_hazard_monitor.ino` and upload it. The board needs a TCP server
   listening on port 8888.

This is a student prototype, not a certified safety device.
