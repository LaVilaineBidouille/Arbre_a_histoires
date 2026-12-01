// --------------------------------------
// i2c_scanner
//
// Version 1
//    This program (or code that looks like it)
//    can be found in many places.
//    For example on the Arduino.cc forum.
//    The original author is not known.
// Version 2, June 2012, Using Arduino 1.0.1
//     Adapted to be as simple as possible by Arduino.cc user Krodal
// Version 3, Feb 26  2013
//    V3 by louarnold
// Version 4, March 3, 2013, Using Arduino 1.0.3
//    by Arduino.cc user Krodal.
//    Changes by louarnold removed.
//    Scanning addresses changed from 0...127 to 1...119,
//    according to the i2c scanner by Nick Gammon
//    https://www.gammon.com.au/forum/?id=10896
// Version 5, March 28, 2013
//    As version 4, but address scans now to 127.
//    A sensor seems to use address 120.
// Version 6, November 27, 2015.
//    Added waiting for the Leonardo serial communication.
//
//
// This sketch tests the standard 7-bit addresses
// Devices with higher bit address might not be seen properly.
//

#include <Wire.h>                                                        // on charge la librairie I2C

void setup() {                                                           // Debut de la fonction SETUP - les instructions s'executent une fois au démarrage ou reset de l'Arduino
  Wire.begin();                                                          // on initialise la librairie I2C

  Serial.begin(9600);                                                    // on initialise la liaison série (communication arduino <-> PC)      
  while (!Serial); // Leonardo: wait for Serial Monitor
  Serial.println("\nI2C Scanner");                                       // on affiche à l'écran
}

void loop() {                                                            // Debut de la fonction LOOP - les instructions s'executent tant que l'Arduino est allumé
  int nDevices = 0;                                                      // au départ on met le nombre des module trouvés à 0

  Serial.println("Scanning...");

  for (byte address = 1; address < 127; ++address) {                      // pour chaque "adress" i2c entre 1 et 127 on réalise les instructions du bloc { ... }
    // The i2c_scanner uses the return value of
    // the Wire.endTransmission to see if
    // a device did acknowledge to the address.
    Wire.beginTransmission(address);                                      // on établit une connexion I2C   
    byte error = Wire.endTransmission();                                  // on ferme la connexion et on note la réponse dans la variable "error"

    if (error == 0) {                                                     // si error = 0 cela indique un echange sans erreur avec un module i2c
      Serial.print("I2C device found at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.print(address, HEX);
      Serial.println("  !");

      ++nDevices;                                                         // un module a été trouvé . On ajoute +1 à la variable "nDevices"
      
    } else if (error == 4) {                                              // si error = 4 cela indique qu'il n'y a pas eu de dialoque i2c à cette adresse
      Serial.print("Unknown error at address 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
    }
  }
  if (nDevices == 0) {                                                    // Aucun module n'a répondu sur le bus i2c
    Serial.println("No I2C devices found\n");
  } else {
    Serial.println("done\n");
  }
  delay(5000); // Wait 5 seconds for next scan                              // on attend 5 secondes avant de relancer un scan
}
