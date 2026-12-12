# Train Accident Prevention (Arduino)

A model-scale system that slows or stops a train when an obstacle is detected on the track ahead.

## Features
- Obstacle detection with an HC-SR04 ultrasonic sensor
- Three states: CLEAR (full speed), CAUTION (slow), STOPPED (motor off, buzzer on)
- Median filtering to ignore noisy readings
- Stops immediately on danger; resumes only after repeated safe readings
- Stops if the sensor returns no echo
- Distance and state shown on the Serial Monitor (9600 baud)

## Components
Arduino Uno, HC-SR04, L298N motor driver, DC motor, red/yellow/green LEDs with 220 ohm resistors, active buzzer, 7-12 V motor supply, jumper wires.

## Wiring
| Part | Arduino pin |
|---|---|
| HC-SR04 TRIG / ECHO | D9 / D10 |
| HC-SR04 VCC / GND | 5V / GND |
| L298N ENA (remove its jumper) | D5 |
| L298N IN1 / IN2 | D7 / D8 |
| Red / Yellow / Green LED | D2 / D3 / D4 |
| Buzzer | D6 |

Connect the motor to L298N OUT1/OUT2. Power the L298N from the motor supply and join its GND to the Arduino GND.

## Run
1. Put `TrainAccidentPrevention.ino` in a folder named `TrainAccidentPrevention`.
2. Open it in the Arduino IDE, select Arduino Uno and the port, then upload.
3. Move an object toward the sensor and watch the motor, LEDs and Serial Monitor.

## Distances
| Obstacle distance | Action |
|---|---|
| Over 35 cm | Full speed |
| 16-35 cm | Slow |
| 15 cm or less | Stop |

A 5 cm margin applies before speeding up again.

## Limitations
This is a classroom-scale prototype, not a railway safety system. The sensor has a short range, and some HC-SR04 variants behave differently when nothing is in range.

## Note
This is a rebuilt version of an earlier academic project whose original files were lost.
