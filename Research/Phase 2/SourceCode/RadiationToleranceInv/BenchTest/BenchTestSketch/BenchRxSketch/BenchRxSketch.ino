//Save data to SD Card
#include <SPI.h> // Not actualy used but needed to compile
#include <RH_ASK.h> // Change Pins in this file
#include <LCD_I2C.h>
#include <SD.h>

LCD_I2C lcd(0x27, 16, 2);

//RX = Pin 5 //Receiver Pin
RH_ASK driver;


String doseRate = "35";

String projectDate = "02/05/2023";
File myFile;
const int chipSelect = 10; //SD Card Chip Select if using Ethernet Shield on Mega else it Pin 10.

void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
if (!driver.init())
         Serial.println("init failed");
         lcd.begin();
lcd.clear();
lcd.backlight();
if (!SD.begin(chipSelect)) {
    Serial.println("Card failed, or not present");
    // don't do anything more:
    while (1);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
lcd.setCursor(0, 0);
lcd.print("ARTI");
lcd.setCursor(6, 0);
lcd.print(projectDate);

Serial.print(projectDate);
Serial.print(" | ");
Serial.print(doseRate);
Serial.print("Gy/Min");
Serial.print(" | ");

//Rx Data From Tx Modules
lcd.setCursor(0, 1);
lcd.print("Rx:");

uint8_t msg[6]; //Length of Message
    uint8_t msglen = sizeof(msg);
    if (driver.recv(msg, &msglen)) // Non-blocking
    {
      int i;
      // Message with a good checksum received, dump it.
      Serial.print("Message: ");
      Serial.print((char*)msg);
      lcd.print((char*)msg);
      Serial.println(" | ");
    }


    //Write data to SD Card Now
 myFile = SD.open("RXdata.csv", FILE_WRITE); //Set file Name

  if (myFile) {
    Serial.println("Writing Data to SD Card.");
    delay(500);
    myFile.print(projectDate); //Project Date
    myFile.print(",");
    myFile.print("RX:"); //Message from TX module
    myFile.print((char*)msg); //Message from TX module
    
    delay(500);
        // close the file:
    myFile.close();
    delay(500);
    lcd.setCursor(11, 1);
lcd.print("SAVED");
    Serial.println("Write 2 SD Card Complete.");
lcd.setCursor(11, 1);
lcd.print("");
  } 
  else 
  {
    // if the file didn't open, print an error:
    Serial.println("error opening SD Card File");
  }



}
