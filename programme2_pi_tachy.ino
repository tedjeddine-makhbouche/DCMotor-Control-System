#include <Wire.h>
#include "rgb_lcd.h"

const int potPin = A0;
const int pwmPin = 6;
const int tachyPin = 2;

volatile unsigned long impulsions = 0;
unsigned long lastTachyTime = 0;
int ppr = 1;
int vitesseMesuree = 0;

int vitesseConsigne = 0;

float Kp = 3.4;
float Ki = 5;
float erreur = 0;
float integral = 0;
float commandePI = 0;

unsigned long periode = 100;
unsigned long lastTime = 0;

rgb_lcd lcd;

void compteurImpulsions() {
  impulsions++;
}

void setup() {
  pinMode(pwmPin, OUTPUT);
  pinMode(tachyPin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(tachyPin), compteurImpulsions, RISING);

  lcd.begin(16, 2);
  lcd.setRGB(0, 255, 0);
  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("   Projet EEA   ");
  lcd.setCursor(0, 1);
  lcd.print("Tachy + PI ON...");
  delay(2000);
  lcd.clear();
}

void loop() {

  unsigned long now = millis();
  if (now - lastTime >= periode) {
    lastTime = now;

    int potValue = analogRead(potPin); 
    vitesseConsigne = map(potValue, 0, 1023, 0, 3000);

    unsigned long impulsionsCopy = impulsions; 
    impulsions = 0;

    vitesseMesuree = (impulsionsCopy * (60000 / periode)) / ppr;

    erreur = vitesseConsigne - vitesseMesuree;

    integral += erreur * (periode / 1000.0);
    integral = constrain(integral, -100, 100);

    commandePI = Kp * erreur + Ki * integral;
    commandePI = constrain(commandePI, 0, 255);

    analogWrite(pwmPin, commandePI);

    lcd.setCursor(0, 0);
    lcd.print("Cons:");
    lcd.print(vitesseConsigne);
    lcd.print("   ");

    lcd.setCursor(0, 1);
    lcd.print("Vit:");
    lcd.print(vitesseMesuree);
    lcd.print("    ");

    Serial.print("Consigne=");
    Serial.print(vitesseConsigne);
    Serial.print(" | Mesuree=");
    Serial.print(vitesseMesuree);
    Serial.print(" | PWM=");
    Serial.println(commandePI);
  }
}
