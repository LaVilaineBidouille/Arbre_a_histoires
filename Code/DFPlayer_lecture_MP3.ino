// code à utiliser avec Schéma minimum DFPLAYER et Arduino_bb.jpg
// le programme lance la lecture d'un fichier mp3 à la fin du setup

#include "DFRobotDFPlayerMini.h"                                     // on charge la librairie DFPlayer
#include <SoftwareSerial.h>                                          // On charge la librairie SoftSerial - on souhaite ajouter un port série supplémentaire
SoftwareSerial softSerial(/*rx =*/4, /*tx =*/5);                     // declaration d'un nouveau port serie sur les broches 4 et 5



DFRobotDFPlayerMini myDFPlayer;                                      // on crée une instance de la librairie DFPlayer avec le nom myDFPlayer



void setup() {                                                        
  // put your setup code here, to run once:
  
  
  
  Serial.begin(115200);                                              // ouverture du port serie pour Serial Monitor (communication ordinateur) à la vitesse de 115200 bauds
  softSerial.begin(9600);                                            // ouverture port serie avec DFPlayer à la vitesse de 9600 bauds
  Serial.println();
  Serial.println(F("DFRobot DFPlayer Mini Demo"));                   // texte vers Serial Monitor
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));   // texte vers Serial Monitor 
  
  if (!myDFPlayer.begin(softSerial, /*isACK = */true, /*doReset = */true)) {  //Use serial to communicate with mp3.  - on initialise l'instance myDFPlayer
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true);
  }
  Serial.println(F("DFPlayer Mini online."));
  
    //----Set volume----
  myDFPlayer.volume(20);  //Set volume value (0~30).

  myDFPlayer.playMp3Folder(24);                                    //play specific mp3 in SD:/MP3/0024.mp3; File Name(0~65535)
}

void loop() {
  // put your main code here, to run repeatedly:
 
  
}
