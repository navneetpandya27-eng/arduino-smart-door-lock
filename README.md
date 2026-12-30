# Arduino Smart Door Lock
Enter a PIN on the keypad; the servo unlocks for 5 seconds and the LCD shows the status.

## Demo
![Project demo](IMG-20261230-WA0001.jpg)

## Parts
Arduino Uno, 4x4 keypad, 16x2 I2C LCD, servo motor, USB power bank

## Wiring
- Keypad rows: D9-D6, columns: D5-D2
- Servo signal: D10
- LCD: SDA to A4, SCL to A5

## Setup
Install the "Keypad" and "LiquidCrystal I2C" libraries, copy `secrets.example.h` to `secrets.h`, set your PIN and upload.
