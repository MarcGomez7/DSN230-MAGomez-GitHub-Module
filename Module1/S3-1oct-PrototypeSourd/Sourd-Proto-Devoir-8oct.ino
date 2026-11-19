#include <Adafruit_CircuitPlayground.h>

// Seuils capacitifs (Ajuster selon le moniteur série si besoin)
int seuilA1 = 600; // Pince A1 : Niveau 1 (Bleu)
int seuilA2 = 600; // Pince A2 : Niveau 2 (Jaune)
int seuilA3 = 600; // Pince A3 : Niveau 3 (Rouge)

void setup() {
  CircuitPlayground.begin(); // Initialise la carte
  Serial.begin(9600);        // Moniteur série pour le débogage
}

void loop() {
  // 1. LIRE les 3 capteurs tactiles capacitifs
  int touchA1 = CircuitPlayground.readCap(A1);
  int touchA2 = CircuitPlayground.readCap(A2);
  int touchA3 = CircuitPlayground.readCap(A3);

  // Débogage Affiche les valeurs dans le moniteur série
  Serial.print("A1 (Bleu): "); Serial.print(touchA1);
  Serial.print(" | A2 (Jaune): "); Serial.print(touchA2);
  Serial.print(" | A3 (Rouge): "); Serial.println(touchA3);

  // 2. DÉCIDER & AGIR

  // NIVEAU 3 NIVEAU CHAUD DOULEUR (Pince A3)
  if (touchA3 > seuilA3) {
    // Clignotement rouge vif
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 255, 0, 0); // Rouge
    }
    CircuitPlayground.playTone(880, 100); // Bip sonore 
    delay(100);
    CircuitPlayground.clearPixels();
    delay(100);
  }
  // NIVEAU 2 NIVEAU INCONFORT (Pince A2)
  else if (touchA2 > seuilA2) {
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 255, 150, 0); // Jaune / Orange
    }
  }
  // NIVEAU 1 NIVEAU FROID / CONFORT (Pince A1)
  else if (touchA1 > seuilA1) {
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 0, 150, 255); // Bleu clair / Froid
    }
  }
  // REPOS Aucune touche
  else {
    CircuitPlayground.clearPixels(); // Éteindre les DELs
  }

  delay(20); // Pause de stabilité
}