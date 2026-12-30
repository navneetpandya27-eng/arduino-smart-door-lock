#include <Keypad.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "secrets.h"

char keys[4][4] = {
  {'1','2','3','A'}, {'4','5','6','B'},
  {'7','8','9','C'}, {'*','0','#','D'}};
byte rowPins[4] = {9, 8, 7, 6};
byte colPins[4] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lockServo;
String entered;

void show(const char *msg) {
  lcd.clear();
  lcd.print(msg);
}

void setup() {
  lcd.init();
  lcd.backlight();
  lockServo.attach(10);
  lockServo.write(0);                 // locked
  show("ENTER PASSWORD");
}

void loop() {
  char k = keypad.getKey();
  if (!k) return;
  if (k == '#') {
    if (entered == DOOR_PIN) {
      show("ACCESS GRANTED");
      lockServo.write(90);
      delay(5000);
      lockServo.write(0);
    } else {
      show("WRONG PASSWORD");
      delay(2000);
    }
    entered = "";
    show("ENTER PASSWORD");
  } else if (k == '*') {
    entered = "";
    show("ENTER PASSWORD");
  } else if (entered.length() < 8) {
    entered += k;
    lcd.setCursor(entered.length() - 1, 1);
    lcd.print('*');
  }
}
