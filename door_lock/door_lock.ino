#include <Keypad.h>
#include "secrets.h"

const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'}, {'4','5','6','B'},
  {'7','8','9','C'}, {'*','0','#','D'}};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const uint8_t RELAY = 10, BUZZER = 11;
const bool RELAY_ON = LOW;               // active-low relay
const unsigned long OPEN_MS = 5000, BLOCK_MS = 30000;
String entered;
byte wrong = 0;

void setup() {
  digitalWrite(RELAY, !RELAY_ON);
  pinMode(RELAY, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}

void checkPin() {
  if (entered == DOOR_PIN) {
    wrong = 0;
    tone(BUZZER, 2000, 150);
    digitalWrite(RELAY, RELAY_ON);
    delay(OPEN_MS);
    digitalWrite(RELAY, !RELAY_ON);
  } else {
    tone(BUZZER, 300, 600);
    if (++wrong >= 3) { delay(BLOCK_MS); wrong = 0; }
  }
  entered = "";
}

void loop() {
  char k = keypad.getKey();
  if (!k) return;
  if (k == '*') entered = "";
  else if (k == '#') checkPin();
  else if (entered.length() < 8) entered += k;
}
