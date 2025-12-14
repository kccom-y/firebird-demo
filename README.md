# firebird-demo

# FireBird Demo (Arduino)

This repository contains the Arduino demo sketch for **FireBird**, an attachable early fire-warning device concept for power banks.  
The demo reads a temperature sensor value and triggers an audible/visual alert using a buzzer and an RGB LED.

## Features
- Reads temperature sensor input (analog)
- Alerts with buzzer (tone) + blinking red LED when temperature exceeds a threshold
- RGB LED manual modes via three buttons

## Hardware (Demo Setup)
- Arduino board (e.g., UNO/Nano)
- Temperature sensor connected to A1 (analog)
- Flame sensor connected to A0 (analog) *(optional / for debugging)*
- Buzzer connected to D8
- RGB LED connected to PWM pins: R(D9), G(D10), B(D11)
- Buttons connected to D2/D3/D4 using `INPUT_PULLUP`

## Pin Mapping
- BTN1: D2  
- BTN2: D3  
- BTN3: D4  
- BUZZER: D8  
- RGB LED: R(D9), G(D10), B(D11)  
- Flame sensor: A0  
- Temp sensor: A1  

## How it works
- If the temperature value is above the threshold, the buzzer beeps and the red LED blinks.
- BTN2 turns the LED solid green (buzzer off).
- BTN3 turns the LED solid blue (buzzer off).
- Otherwise, all outputs are turned off.

## How to run
1. Open `firebird_demo.ino` in Arduino IDE
2. Select board/port
3. Upload to the Arduino
4. Open Serial Monitor (9600 baud) to check debug output
