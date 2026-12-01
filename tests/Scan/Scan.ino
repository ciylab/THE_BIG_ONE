#include <Wire.h>

void setup() {
  Serial.begin(115200);
  while (!Serial); // Attend l'ouverture du Moniteur Série

  Serial.println("\n--- Demarrage du Scanner I2C (Renesas) ---");
  Wire.begin();
  Wire.setClock(100000); // Vitesse standard 100 kHz
}

void loop() {
  byte error, address;
  int nDevices = 0;

  Serial.println("Scan en cours...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Peripherique I2C trouve a l'adresse 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println(" !");
      nDevices++;
    } else if (error == 4) {
      Serial.print("Erreur inconnue a l'adresse 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (nDevices == 0) {
    Serial.println("Aucun peripherique I2C trouve (verifiez les pull-ups ou le cablage).\n");
  } else {
    Serial.println("Scan termine.\n");
  }

  delay(3000); // Nouveau scan toutes les 3 secondes
}
