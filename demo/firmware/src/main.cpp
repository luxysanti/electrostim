#include <Arduino.h>

// Define the pin connected to the PMCU input of your op-amp circuit
const int pulsePin = 9; 

void setup() {
  // Configure pin as output and ensure it starts in a safe LOW state
  pinMode(pulsePin, OUTPUT);
  digitalWrite(pulsePin, LOW); 
  
  // Optional: Add a brief delay before stimulation begins 
  // to give you time to step away from the keyboard
  delay(3000); 
}

void loop() {
  // 1. The Burst Phase: 50 Hz for 0.5 seconds (25 cycles)
  for (int i = 0; i < 25; i++) {
    digitalWrite(pulsePin, HIGH);
    delayMicroseconds(200);
    digitalWrite(pulsePin, LOW);
    
    delay(19); 
    delayMicroseconds(800);
  }

  // 2. The Reset Phase: Complete silence for 0.5 seconds
  delay(500);
}