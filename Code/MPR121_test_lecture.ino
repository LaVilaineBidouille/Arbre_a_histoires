/*********************************************************
This is a library for the MPR121 12-channel Capacitive touch sensor

Designed specifically to work with the MPR121 Breakout in the Adafruit shop
  ----> https://www.adafruit.com/products/

These sensors use I2C communicate, at least 2 pins are required
to interface

Adafruit invests time and resources providing this open source code,
please support Adafruit and open-source hardware by purchasing
products from Adafruit!

Written by Limor Fried/Ladyada for Adafruit Industries.
BSD license, all text above must be included in any redistribution
**********************************************************/

#include <Wire.h>                                                            // on charge la librairie i2c
#include "Adafruit_MPR121.h"                                                 // on charge la librairie MPR121


Adafruit_MPR121 cap = Adafruit_MPR121();                                      // on initialise la librairie sous le nom "cap"            

// Keeps track of the last pins touched
// so we know when buttons are 'released'
uint16_t lasttouched = 0;                                                     // on declare un variable pour l'etat des touches au loop précédent     
uint16_t currtouched = 0;                                                     // on declare un variable  pour l'état des touches au loop actuel

void setup() {
  Serial.begin(9600);

  while (!Serial) { // needed to keep leonardo/micro from starting too fast!
    delay(10);
  }

  Serial.println("Adafruit MPR121 Capacitive Touch sensor test");

  // Default address is 0x5A, if tied to 3.3V its 0x5B
  // If tied to SDA its 0x5C and if SCL then 0x5D
  if (!cap.begin(0x5A)) {                                                      // pas de réponse à l'adresse 5A hex : Vérifier le cablage !
    Serial.println("MPR121 not found, check wiring?");
    while (1);
  }
  Serial.println("MPR121 found!");

  // This is generally recommended since it seems to work well for most setups.
  // Can remove if wanting to manually configure touch channels (CDC and CDT).
  Serial.println("Running auto configuration.");
  cap.setAutoconfig(true);                                                      // on lance un auto calibrage des touches

  Serial.println("Initialization complete.");
}

void loop() {
  // Get the currently touched pads
  currtouched = cap.touched();                                                  // on interroge le module pour connaitre la valeur globale des touches en contact 
                                                                                // et on place cette valeur dans la variable currtouched
                                                                                // l'entrée 0 du module à pour valeur 1
                                                                                // l'entrée 1 du module à pour valeur 2
                                                                                // l'entrée 2 du module à pour valeur 4
                                                                                // l'entrée 3 du module à pour valeur 8
                                                                                //    .... 
                                                                                // l'entrée 9 du module à pour valeur 512
                                                                                // l'entrée 10 du module à pour valeur 1024
                                                                                // l'entrée 11 du module à pour valeur 2048
  
                                                                                // si plusieurs touches sont activées alors les valeurs s'additionnent

  Serial.println(currtouched);                                                  // on imprime cette valeur dans le Serial Monitor    

  lasttouched=currtouched;                                                      // on stocke cette valeur dans la variable lasttouched
  
  delay(100);
}
