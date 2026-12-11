# Car Automation with Arduino

A simulated car dashboard on an Arduino Mega. It handles engine start, seat belt and door warnings, automatic headlights, air conditioning and fuel alerts, and shows status messages on a 16×2 LCD. The circuit is designed and simulated in Proteus.

## Features

| Function | Input | Behavior |
| --- | --- | --- |
| Engine start | Push button | Starts only when the door switch allows it and the seat belt is fastened |
| Seat belt warning | Switch | Red LED and buzzer if the belt is unfastened while the engine runs |
| Door check | Switch | Pink RGB LED shows the door state; in the blocking state the engine is stopped and the LCD shows a warning |
| Automatic headlights | LDR | Blue LED turns on below a light threshold |
| Air conditioning | Temperature sensor (analog, 10 mV/°C) | AC fan motor turns on above 25 °C |
| Fuel level | Potentiometer (0–100 %) | Yellow LED below 10 %, blinking below 5 %, engine stops at 0 % |

Every state change is printed on the LCD ("Motor Calisiyor", "Emniyet Kemeri Takili Degil!", "Farlar Acik", ...).

## Pinout

| Component | Pin |
| --- | --- |
| LCD (RS, EN, D4–D7) | 22, 23, 24–27 |
| Engine button / seat belt / door switch | 2 / 3 / 4 (internal pull-ups) |
| Temperature sensor / LDR / fuel potentiometer | A0 / A1 / A2 |
| Red / blue / yellow LED | 5 / 6 / 7 |
| RGB LED (R, G, B) | 8, 9, 10 |
| Buzzer | 11 |
| Engine motor / AC motor | 12 / 13 |

## Files

| Path | What it is |
| --- | --- |
| `Kodlar/Kodlar.ino` | Arduino sketch |
| `Kodlar/*.hex` | Compiled firmware, loaded into the Proteus simulation |
| `Devre.pdsprj` | Proteus project with the circuit |

## Run

- **In Proteus:** open `Devre.pdsprj`, point the Arduino Mega's program file to `Kodlar/Kodlar.ino.mega.hex` and start the simulation.
- **On hardware:** open `Kodlar/Kodlar.ino` in the Arduino IDE, select Arduino Mega 2560 and upload.

## Stack

C++ (Arduino) · Arduino Mega 2560 · LiquidCrystal · Proteus
