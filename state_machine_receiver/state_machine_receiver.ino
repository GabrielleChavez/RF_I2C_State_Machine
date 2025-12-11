#include <SPI.h>
#include <RH_RF69.h>

/*
This program establishes a receiver and prints the result when a prime number is read.
*/

// Receiver Variables 
const int CS_pin = 6;
const int INT_pin = 2;
const int RST_pin = 7;

RH_RF69 myTrans(CS_pin, INT_pin);


enum States {
  ISPRIME,
  INCREMENT,
  TRANSMIT
};

States myState = ISPRIME;


// Button Variables
const int B1_pin = 8;
const int B2_pin = 9;

void setup() {
  // Initialize the receiver 

  Serial.begin(9600);

  pinMode(RST_pin, OUTPUT);
  pinMode(B1_pin, INPUT_PULLUP);
  pinMode(B2_pin, INPUT_PULLUP);
  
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

  static byte RXbyte = 1;
  static byte TXbyte = 1;

  switch (myState) {
    case ISPRIME:
      if (myTrans.available()) { //Listen for a byte
          byte buffer[10];
          byte length = sizeof(buffer);
          if (myTrans.recv(buffer, &length)) {
            RXbyte = buffer[0];
            Serial.print("Received ");
            Serial.println(RXbyte);
          }
      }
      break;
    case INCREMENT:
      if (TXbyte == 42) {
        TXbyte = 1;
      } else {
        TXbyte += 1;
      }
      break;
    case TRANSMIT:
      byte radiopacket[1] = { TXbyte };
      Serial.print("Sending ");
      Serial.println(TXbyte);

      myTrans.send(radiopacket, sizeof(radiopacket));
      myTrans.waitPacketSent();
      delay(500);
      myState = ISPRIME;
      break;

    default:
    // default state is listening for a byte
      if (digitalRead(B1_pin) == LOW) {
        myState = INCREMENT;
        delay(500);
        break;
      } 

      if (digitalRead(B2_pin) == LOW) {
        myState = TRANSMIT;
        delay(500);
        break;
      }

      break;
  }
  

}
