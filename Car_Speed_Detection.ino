/*
=========================================================
        Future Science Hub
---------------------------------------------------------
 Project Name : IR Sensor Speed Monitor
 Developer    : Harpal Makwana
 Company      : Future Science Hub

 YouTube      : Future Science Hub
 Instagram    : @future_science_Hub
 WhatsApp     : +91 9313758130

 Description:
 Measures object speed using two IR sensors
 and displays speed on 16x2 I2C LCD.
=========================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int sensor1 = 2;
const int sensor2 = 3;

unsigned long time1 = 0;
unsigned long time2 = 0;
float speed = 0;

// Distance between sensors (in meters)
float distance = 0.2;   // 20 cm

void setup() {

  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);

  lcd.init();
  lcd.backlight();

  // Startup Screen
  lcd.setCursor(0, 0);
  lcd.print("Future Science");

  lcd.setCursor(0, 1);
  lcd.print("Hub Present");

  delay(3000);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Speed Monitor");

  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);
  lcd.clear();
}

void loop() {

  if (digitalRead(sensor1) == LOW) {

    time1 = millis();

    // Wait for second sensor
    while (digitalRead(sensor2) == HIGH);

    time2 = millis();

    float timeTaken = (time2 - time1) / 1000.0;

    speed = distance / timeTaken;
    speed = speed * 3.6;  // Convert m/s to km/h

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Vehicle Speed");

    lcd.setCursor(0, 1);
    lcd.print(speed);
    lcd.print(" km/h");

    delay(3000);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Future Science");

    lcd.setCursor(0, 1);
    lcd.print("Hub");

    delay(2000);

    lcd.clear();
  }
}
