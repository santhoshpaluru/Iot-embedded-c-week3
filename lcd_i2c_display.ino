#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int SENSOR = A0;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Sensor Monitor");
  delay(1500);
  lcd.clear();
}

void loop() {
  int raw = analogRead(SENSOR);
  float tempC = raw * 5.0 / 1023.0 * 100.0;

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(tempC, 1);
  lcd.print((char)223);
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("ADC:  ");
  lcd.print(raw);
  lcd.print("    ");

  delay(1000);
}
