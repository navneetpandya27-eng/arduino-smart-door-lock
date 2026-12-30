# Arduino Smart Door Lock
Keypad PIN opens an electronic lock for 5 seconds. 3 wrong tries block it for 30 seconds.

## Parts
Arduino Uno, 4x4 keypad, relay module, 12V solenoid lock, 12V supply, 1N4007 diode, buzzer

## Wiring
- Keypad rows: D9-D6, columns: D5-D2
- Relay IN: D10, Buzzer: D11
- Lock on 12V through relay COM/NO, diode across the lock (stripe to +)

## Setup
1. Install the "Keypad" library.
2. Copy `secrets.example.h` to `secrets.h` and set your PIN.
3. Upload, then type the PIN and press `#`. Press `*` to clear.
![Project demo](1000877241.jpg)
