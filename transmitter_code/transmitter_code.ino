#include <Wire.h> 
 
const int POT_PIN = A0;   // Potentiometer input 
const int LED_PIN = 8;    // LED output pin 
 
void setup() { 
  Serial.begin(9600); 
  Wire.begin();           // Start I2C as master 
  pinMode(LED_PIN, OUTPUT); 
} 
 
void loop() { 
  // Read potentiometer (0–1023) 
  byte potValue = analogRead(POT_PIN) * 255. / 1023.; 
 
  // Send byte to peripheral  
  Wire.beginTransmission(0x09); 
  Wire.write(potValue); 
  Wire.endTransmission(); 
 
  delay(10); // small delay for stability 
 
  // Request comparison result  
  Wire.requestFrom(0x09, 1); 
 
  while (Wire.available() < 1) { 
    // wait for data 
  } 
 
  bool compareResult = Wire.read();  // 1 or 0 from peripheral 
 
  // Light LED if 1, off if 0 
  if (compareResult == true) { 
    digitalWrite(LED_PIN, HIGH); 
  } else { 
    digitalWrite(LED_PIN, LOW); 
  } 
 
  delay(500); // Adjust loop speed 
} 