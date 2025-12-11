#include <SPI.h>
#include <RH_RF69.h>

/*
This program establishes a receiver
*/
const int CS_pin = 7;
const int INT_pin = 2;
const int RST_pin = 8;

RH_RF69 myTrans(CS_pin, INT_pin);


void setup() {
  // Initialize the receiver 

  Serial.begin(9600);

  pinMode(RST_pin, OUTPUT);

  digitalWrite(RST_pin, LOW);
  delay(100);
  digitalWrite(RST_pin, HIGH);
  delay(10);
  digitalWrite(RST_pin, LOW);
  delay(10);

  Serial.println("Initializing transceiver..."); 

  if (!myTrans.init()) {
    Serial.println("Initialize failed");
  } 

  if (!myTrans.setFrequency(915.0)) {
    Serial.println("Setting Freq failed");
  } 
 myTrans.setTxPower(17, true);
 Serial.println("Initializing complete."); 
}

void loop() {

  static byte RXbyte = 0;

  if (myTrans.available()) { //Listen for a byte
    byte buffer[10];
    byte length = sizeof(buffer);
    if (myTrans.recv(buffer, &length)) {
      RXbyte = buffer[0];
      Serial.print("Received ");
      Serial.println(RXbyte);
    }
  }
  

}
