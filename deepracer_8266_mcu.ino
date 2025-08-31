/*
  DeepRacer ESP8266 NodeMCU v3 ESC Control
  
  Controls an Electronic Speed Controller (ESC) for RC car using NodeMCU v3:
  - Pin D1 (GPIO5): Throttle control (forward/reverse)
  - Pin D2 (GPIO4): Steering control (left/right)
  - Pin D3 (GPIO0): Auxiliary control (optional features)
  
  Wiring for each ESC/Servo:
  - White/Yellow → Signal pin (D1, D2, D3)
  - Black/Brown → GND
  - Red → 3.3V or 5V (depending on servo requirements)
*/

#include <Servo.h>

Servo throttleESC;
Servo steeringESC;
Servo auxESC;

// Pin definitions for NodeMCU v3
const int THROTTLE_PIN = D1;  // GPIO5
const int STEERING_PIN = D2;  // GPIO4
const int AUX_PIN = D3;       // GPIO0

void setup() {
  Serial.begin(115200);
  Serial.println("DeepRacer NodeMCU v3 ESC Control Starting...");
  
  // Attach ESCs to pins
  throttleESC.attach(THROTTLE_PIN);
  steeringESC.attach(STEERING_PIN);
  auxESC.attach(AUX_PIN);
  
  // Set all to neutral and wait
  throttleESC.writeMicroseconds(1500);
  steeringESC.writeMicroseconds(1500);
  auxESC.writeMicroseconds(1500);
  delay(2000);
  
  Serial.println("Ready! Commands:");
  Serial.println("f=forward, b=backward, l=left, r=right, s=stop");
  Serial.println("1=slow_fwd, 2=fast_fwd, 3=slow_rev, 4=fast_rev");
  Serial.println("a=aux_on, z=aux_off, t=test_sweep");
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();
    
    switch (command) {
      case 'f': // Forward
        throttleESC.writeMicroseconds(1400);
        Serial.println("Forward (1400us)");
        break;
      case 'b': // Backward  
        throttleESC.writeMicroseconds(1600);
        Serial.println("Backward (1600us)");
        break;
      case '1': // Slow forward
        throttleESC.writeMicroseconds(1450);
        Serial.println("Slow Forward (1450us)");
        break;
      case '2': // Fast forward
        throttleESC.writeMicroseconds(1300);
        Serial.println("Fast Forward (1300us)");
        break;
      case '3': // Slow reverse
        throttleESC.writeMicroseconds(1550);
        Serial.println("Slow Reverse (1550us)");
        break;
      case '4': // Fast reverse
        throttleESC.writeMicroseconds(1700);
        Serial.println("Fast Reverse (1700us)");
        break;
      case 'l': // Left
        steeringESC.writeMicroseconds(1700);
        Serial.println("Left (1700us)");
        break;
      case 'r': // Right
        steeringESC.writeMicroseconds(1300);
        Serial.println("Right (1300us)");
        break;
      case 's': // Stop
        throttleESC.writeMicroseconds(1500);
        steeringESC.writeMicroseconds(1500);
        auxESC.writeMicroseconds(1500);
        Serial.println("STOP - All neutral (1500us)");
        break;
      case 'a': // Auxiliary on
        auxESC.writeMicroseconds(1700);
        Serial.println("Auxiliary ON (1700us)");
        break;
      case 'z': // Auxiliary off
        auxESC.writeMicroseconds(1300);
        Serial.println("Auxiliary OFF (1300us)");
        break;
      case 't': // Test signal sweep
        Serial.println("Testing throttle signal sweep...");
        for(int i = 1000; i <= 2000; i += 100) {
          throttleESC.writeMicroseconds(i);
          Serial.print("Throttle: ");
          Serial.print(i);
          Serial.println("us");
          delay(500);
        }
        throttleESC.writeMicroseconds(1500);
        Serial.println("Test complete - back to neutral");
        break;
      case 'u': // Test steering sweep
        Serial.println("Testing steering signal sweep...");
        for(int i = 1000; i <= 2000; i += 100) {
          steeringESC.writeMicroseconds(i);
          Serial.print("Steering: ");
          Serial.print(i);
          Serial.println("us");
          delay(500);
        }
        steeringESC.writeMicroseconds(1500);
        Serial.println("Steering test complete - back to neutral");
        break;
    }
  }
}
