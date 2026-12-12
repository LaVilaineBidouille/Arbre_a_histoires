#include "DFRobotDFPlayerMini.h"
#include <SoftwareSerial.h>
SoftwareSerial softSerial(/*rx =*/4, /*tx =*/5);



DFRobotDFPlayerMini myDFPlayer;



void setup() {
  // put your setup code here, to run once:
  
  pinMode(6, INPUT_PULLUP);
  
  Serial.begin(115200);
softSerial.begin(9600);
  Serial.println();
  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));
  
  if (!myDFPlayer.begin(softSerial, /*isACK = */true, /*doReset = */true)) {  //Use serial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true);
  }
  Serial.println(F("DFPlayer Mini online."));
  
  //myDFPlayer.setTimeOut(500); //Set serial communictaion time out 500ms
  
  //----Set volume----
  myDFPlayer.volume(20);  //Set volume value (0~30).

  myDFPlayer.playMp3Folder(24); //play specific mp3 in SD:/MP3/0004.mp3; File Name(0~65535)
}

void loop() {
  // put your main code here, to run repeatedly:
 
  byte etat= digitalRead(6);
  if(etat==1){
    myDFPlayer.next();
  }
  Serial.println(etat);
}
