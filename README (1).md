# Flood Victim Location and Rescue Support System

An Arduino UNO-based student prototype that demonstrates two local alert conditions:
1. An SOS pushbutton is pressed.
2. The measured distance to the water surface becomes at least 5 cm closer than the dry-level baseline.

When SOS is pressed, the buzzer and LED flash rapidly. When water is detected, the buzzer and LED remain ON. The system prints distance and alert states to the Serial Monitor.

> **Scope and safety:** This is an educational prototype, not a certified flood-warning or emergency-rescue device. It does not independently locate a person or send GPS coordinates or RF messages in the sketch currently included here. Do not rely on it for real-world rescue or life-safety decisions.

## Hardware used by this sketch

- Arduino UNO
- HC-SR04 ultrasonic sensor
- SOS pushbutton
- Buzzer
- LED
- 220-ohm resistor for the LED
- Breadboard and jumper wires

## Pin connections

| Component | Arduino UNO connection |
|---|---|
| SOS pushbutton | One terminal to D2, other terminal to GND |
| Buzzer positive (+) | D8 |
| Buzzer negative (-) | GND |
| LED anode (+) | D13 through a 220-ohm resistor |
| LED cathode (-) | GND |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |

Use a suitable driver transistor if the buzzer draws more current than an Arduino pin can safely supply. Check the buzzer's specifications.

## How the code works

1. On startup, the Arduino takes up to 10 valid ultrasonic readings to calculate the dry-level baseline.
2. The sensor measures the distance to the surface below it.
3. If the distance becomes at least 5 cm smaller than the baseline for two consecutive readings, `waterDetected` becomes true.
4. The pushbutton uses `INPUT_PULLUP`, so pressing it connects D2 to GND and reads LOW.
5. SOS has priority over water detection: SOS produces rapid beeping; water detection produces a continuous alert.
6. If neither condition is active, the buzzer and LED are switched OFF.

## Upload and test

1. Open `src/flood_victim_alert.ino` in the Arduino IDE.
2. Select **Tools → Board → Arduino UNO**.
3. Select the correct port under **Tools → Port**.
4. Upload the sketch.
5. Open **Tools → Serial Monitor** and set the baud rate to **9600**.
6. Keep the sensor stable and pointed toward the water surface. Allow the startup calibration to finish while the water is at its normal dry/reference level.
7. For a bench demonstration, carefully move a flat target closer to the sensor to simulate a rising surface. Press the SOS button to test the manual alert.

## Important limitations

- The sensor must face the surface being monitored; the distance threshold is a demonstration setting and must be calibrated for the installation.
- HC-SR04 is not waterproof and must not be exposed to floodwater. Use a suitable waterproof sensor and enclosure for any further prototype development.
- Reflections, ripples, angled surfaces, obstructions, and sensor placement can cause false readings.
- The code in this repository does not include RF transmitter/receiver or GPS handling. Those features must be added and tested separately before the project description claims them as implemented.
- This device is not validated for field deployment or emergency use.

## Repository structure

```text
Flood_Victim_Location_Hackathon_Repository/
├── README.md
├── docs/
│   └── project-notes.md
├── hardware/
│   └── components-and-wiring.md
└── src/
    ├── README.md
    └── flood_victim_alert.ino
```

## Team

| Name | Register ID |
|---|---|
| Logith S | 26ec149 |
| Guru Prasath S | 26ad050 |
| Shamirtha C S | 26ec349 |
| Anandhiya C | 26sc002 |
| Keerthi Sree B | 26cs180 |

## Institution

KPR Institute of Engineering and Technology (KPRIET)  
Department of Electronics and Communication Engineering
