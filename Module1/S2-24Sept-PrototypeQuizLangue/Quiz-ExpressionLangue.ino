#include <Adafruit_CircuitPlayground.h>

int drapeauIndex = 0; // 0 = Québec, 1 = Colombie, 2 = Guatemala

void setup() {
  CircuitPlayground.begin();
  randomSeed(analogRead(0)); 
}

void loop() {
  // 1. Choisir un drapeau au hasard parmi les 3
  drapeauIndex = random(0, 3);

  // 2. Afficher les couleurs du drapeau sélectionné
  if (drapeauIndex == 0) {
    // QUÉBEC : Fleurdelisé (Bleu et Blanc)
    for (int i = 0; i < 10; i++) {
      if (i == 0 || i == 2 || i == 5 || i == 7) {
        CircuitPlayground.setPixelColor(i, 255, 255, 255); // Blanc (Fleurs de lys / Croix)
      } else {
        CircuitPlayground.setPixelColor(i, 0, 50, 255);     // Bleu royal
      }
    }
  } 
  else if (drapeauIndex == 1) {
    // COLOMBIE : Jaune (50%), Bleu, Rouge
    for (int i = 0; i < 10; i++) {
      if (i < 5) CircuitPlayground.setPixelColor(i, 255, 255, 0);    // Jaune
      else if (i < 8) CircuitPlayground.setPixelColor(i, 0, 0, 255); // Bleu
      else CircuitPlayground.setPixelColor(i, 255, 0, 0);            // Rouge
    }
  } 
  else {
    // GUATEMALA : Bleu ciel, Blanc, Bleu ciel
    for (int i = 0; i < 10; i++) {
      if (i < 3 || i >= 7) CircuitPlayground.setPixelColor(i, 0, 150, 255); // Bleu ciel
      else CircuitPlayground.setPixelColor(i, 255, 255, 255);               // Blanc
    }
  }

  // Temps d'observation du drapeau : 3,5 secondes (3500 ms)
  delay(3500);

  // Signal sonore : C'est le moment de parler !
  CircuitPlayground.playTone(600, 150);

  // 3. Écouter le microphone pendant 3 secondes (300 x 10ms)
  boolean aParle = false;
  for (int temps = 0; temps < 300; temps++) {
    int niveauSon = CircuitPlayground.mic.soundPressureLevel(10);
    
    if (niveauSon > 65) {
      aParle = true;
      break; 
    }
    delay(10);
  }

  // 4. Résultat
  if (aParle) {
    // VICTOIRE : Vert + Son de succès
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 0, 255, 0);
    }
    CircuitPlayground.playTone(523, 150);
    CircuitPlayground.playTone(659, 150);
    CircuitPlayground.playTone(784, 300);
  } else {
    // ÉCHEC : Rouge + Son d'erreur
    for (int i = 0; i < 10; i++) {
      CircuitPlayground.setPixelColor(i, 255, 0, 0);
    }
    CircuitPlayground.playTone(200, 400);
  }

  delay(1200); 
  CircuitPlayground.clearPixels(); // Éteindre les DELs
  delay(1500); // Pause avant la prochaine manche
}