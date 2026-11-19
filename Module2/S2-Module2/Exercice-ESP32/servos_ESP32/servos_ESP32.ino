#include <ESP32Servo.h>

// Déclaration des objets servo
Servo servo1;
Servo servo2;

// Déclaration des pins (broches) associées aux servos
const int servo1Pin = 25;
const int servo2Pin = 26;

// Rapidité des servos
const int vitesseServo = 1; // La valeur est en millisecondes (1000 ms = 1 s). Temps entre chaque pas (angle, step) de servo 

// Déclaration des pins pour la communication sérielle avec l'Adafruit CP Express
const int rx1Pin = 32;
const int tx1Pin = 33;

// Paramètres nécessaires pour l'EXMEPLE 3 qui fait bouger deux servos dans des directions opposées
int angle = 0;
int direction = 1;
unsigned long previousMillis = 0;
const unsigned long interval = 15; // Comme la variable vitesseServo, en millisecondes. Temps entre chaque pas (angle, step) de servo 

// Paramètes pour EXEMPLE 4 qui fait bouger les servos aléatoirement
const unsigned long moveDuration = 2000; // variable en millisecondes. Temps pour la totalité du mouvement, et non pour chaque pas


void setup() {

  // Ouvertures des ports sériels
  Serial.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, rx1Pin, tx1Pin);

  // Fonction qui connecte les broches déclarées aux lignes 8 et 9 (servo1Pin, et servo2Pin) aux objets servos (servo1, servo2)
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);

  // Inititalisation des positions respectives des servos
  servo1.write(0);
  servo2.write(0);

  // Délai de 1 seconde avant le début de loop
  delay(1000);

  // Génération d'une séquence aléatoire pour l'EXEMPLE 4
  randomSeed(42);

}

void loop() {

  //// EXEMPLE 1 (ACTIVITÉES 1 ET 2)
  //// 0 à 180 pour deux servos en même temps

  for (int angle = 0; angle <= 180; angle++) {
    Serial.println(angle);
    servo1.write(angle);
    servo2.write(angle);
    delay(vitesseServo);
  }
  delay(500);

  // Retour de 180 à 0°
  for (int angle = 180; angle >= 0; angle--) {
    Serial.println(angle);
    servo1.write(angle);
    servo2.write(angle);
    delay(vitesseServo);
  }
  delay(500);




  //// EXEMPLE 2 (ACTIVITÉES 2)
  //// Un servo à la fois

  // for (int angle = 0; angle <= 180; angle++) {
  //   Serial.println(angle);
  //   servo1.write(angle);
  //   delay(vitesseServo);
  // }
  // delay(500);

  // // Retour de 180 à 0°
  // for (int angle = 180; angle >= 0; angle--) {
  //   Serial.println(angle);
  //   servo1.write(angle);
  //   delay(vitesseServo);
  // }
  // delay(500);

  // for (int angle = 0; angle <= 180; angle++) {
  //   Serial.println(angle);
  //   servo2.write(angle);
  //   delay(vitesseServo);
  // }
  // delay(500);

  // // Retour de 180 à 0°
  // for (int angle = 180; angle >= 0; angle--) {
  //   Serial.println(angle);
  //   servo2.write(angle);
  //   delay(vitesseServo);
  // }
  // delay(500);




  //// EXEMPLE 3 (ACTIVITÉES 2)
  //// 0° à 180° pour un servo, 180° à 0° pour l'autre

  // unsigned long currentMillis = millis();

  // if (currentMillis - previousMillis >= interval) {
  //   previousMillis = currentMillis;

  //   // Servo 1
  //   servo1.write(angle);

  //   // Servo 2 dans le sens opposé
  //   servo2.write(180 - angle);

  //   // Avancer/reculer
  //   angle += direction;

  //   // Arrivé à 180°
  //   if (angle >= 180) {
  //     angle = 180;
  //     direction = -1;
  //   }

  //   // Arrivé à 0°
  //   if (angle <= 0) {
  //     angle = 0;
  //     direction = 1;
  //   }
  // }




  //// EXMEPLE 4 (ACTIVITÉES 2)
  //// Mouvements aléatoires lissés

  // int start1 = servo1.read();
  // int start2 = servo2.read();
  // int target1 = random(0, 121);
  // int target2 = random(50, 180);

  // unsigned long moveStart = millis();

  // while (millis() - moveStart < moveDuration) {
  //   float progress = (float)(millis() - moveStart) / moveDuration;
  //   int eased1 = start1 + (target1 - start1) * progress;
  //   int eased2 = start2 + (target2 - start2) * progress;

  //   servo1.write(eased1);
  //   servo2.write(eased2);
  // }

  // servo1.write(target1);
  // servo2.write(target2);




  //// EXMEPLE 5
  //// Réception de deux valeurs de senseurs du CP

  if (Serial1.available()) {
    String frame = Serial1.readStringUntil('\n');
    frame.trim();
  
    int commaIndex = frame.indexOf(',');
    if (commaIndex > 0) {
      float firstValue = frame.substring(0, commaIndex).toFloat();
      float secondValue = frame.substring(commaIndex + 1).toFloat();
  
      servo1.write(round(constrain(firstValue, 0.0, 1.0) * 180.0));
      servo2.write(round(constrain(secondValue, 0.0, 1.0) * 180.0));
    }
  }





}