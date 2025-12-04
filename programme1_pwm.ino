#include <Wire.h>
#include "rgb_lcd.h"

const int potPin = A0;        
const int pwmPin = 6;         
const int vitesseMax = 3000;  

rgb_lcd lcd;

unsigned long periode = 2000; 
unsigned long lastTime = 0;
bool moteurOn = false;

int dutyCycle = 0;
int vitesseEstimee = 0;

void setup() {
  pinMode(pwmPin, OUTPUT);
  lcd.begin(16, 2);
  lcd.setRGB(0, 255, 0);
  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("  Projet EEA ");
  lcd.setCursor(0, 1);
  lcd.print(" Initialisation ");
  delay(2000);
  lcd.clear();
}

void loop() {
  int potValue = analogRead(potPin);
  dutyCycle = map(potValue, 0, 1023, 0, 100);

  vitesseEstimee = map(dutyCycle, 0, 100, 0, vitesseMax);

  unsigned long tempsOn = (periode * dutyCycle) / 100;
  unsigned long tempsOff = periode - tempsOn;

  unsigned long now = millis();

  if (moteurOn && (now - lastTime >= tempsOn)) {
    analogWrite(pwmPin, 0);
    moteurOn = false;
    lastTime = now;
  } 
  else if (!moteurOn && (now - lastTime >= tempsOff)) {
    analogWrite(pwmPin, 255);
    moteurOn = true;
    lastTime = now;
  }

  lcd.setCursor(0, 0);
  lcd.print("Duty: ");
  lcd.print(dutyCycle);
  lcd.print("%     ");

  lcd.setCursor(0, 1);
  lcd.print("Vit: ");
  lcd.print(vitesseEstimee);
  lcd.print(" tr/min");

  Serial.print("Etat: ");
  Serial.print(moteurOn ? "ON " : "OFF ");
  Serial.print(" - Duty: ");
  Serial.print(dutyCycle);
  Serial.print("% - PWM: ");
  Serial.println(moteurOn ? 255 : 0);

  delay(100);
}
