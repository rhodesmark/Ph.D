#include <SPI.h> // Not actualy used but needed to compile
#include <LCD_I2C.h>

String shieldingMaterial = "CONTROL";
String projectDate = "02/05/2023";

LCD_I2C lcd(0x27, 16, 2);


void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);

lcd.begin();
lcd.clear();
lcd.backlight();
  //LCD Print values First
lcd.setCursor(0, 0);
lcd.print("ARTI");
lcd.setCursor(6, 0);
lcd.print(projectDate);
lcd.setCursor(0, 1);
lcd.print("M:");
lcd.setCursor(2, 1);
lcd.print(shieldingMaterial);
}

void loop() {
  // put your main code here, to run repeatedly:


//Serial.print values second
Serial.print("ARTI");
Serial.print(" | ");
Serial.print(projectDate);
Serial.print(" | ");
Serial.print(shieldingMaterial);
Serial.print(" | ");


}
