// ====================================
// BLUETOOTH ROBOT CONTROL
// ====================================
// Include Arduino library for microcontroller functions
#include <Arduino.h>

// ====================================
// PIN DEFINITIONS
// ====================================
// Motor A (Left) - PWM speed control pin
const int ena = 34;
// Motor A (Left) - Direction control pin 1
const int in1 = 35;
// Motor A (Left) - Direction control pin 2
const int in2 = 32;
// Motor B (Right) - Direction control pin 1
const int in3 = 33;
// Motor B (Right) - Direction control pin 2
const int in4 = 25;
// Motor B (Right) - PWM speed control pin
const int enb = 26;

// ====================================
// SETUP FUNCTION - Initializes pins and serial communication
// ====================================
void setup() {
  // Initialize Serial communication at 115200 baud rate for Bluetooth module
  Serial.begin(115200);
  // Set ena pin as output for motor speed control
  pinMode(ena, OUTPUT);
  // Set in1 pin as output for motor direction control
  pinMode(in1, OUTPUT);
  // Set in2 pin as output for motor direction control
  pinMode(in2, OUTPUT);
  // Set in3 pin as output for motor direction control
  pinMode(in3, OUTPUT);
  // Set in4 pin as output for motor direction control
  pinMode(in4, OUTPUT);
  // Set enb pin as output for motor speed control
  pinMode(enb, OUTPUT);
}

// ====================================
// FORWARD FUNCTION - Moves robot straight forward
// ====================================
void forward() {
  // Left motor: in1=HIGH, in2=LOW (motor spins forward)
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  // Right motor: in3=HIGH, in4=LOW (motor spins forward)
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);    
  // Set left motor to full speed (255)
  analogWrite(ena, 255);
  // Set right motor to full speed (255)
  analogWrite(enb, 255);
}

// ====================================
// BACKWARD FUNCTION - Moves robot straight backward
// ====================================
void backward() {
  // Left motor: in1=LOW, in2=HIGH (motor spins backward)
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  // Right motor: in3=LOW, in4=HIGH (motor spins backward)
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);    
  // Set left motor to speed 200
  analogWrite(ena, 200);
  // Set right motor to speed 200
  analogWrite(enb, 200);
}

// ====================================
// RIGHT FUNCTION - Turns robot to the right
// ====================================
void right() {
  // Left motor: in1=HIGH, in2=LOW (forward)
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  // Right motor: in3=LOW, in4=HIGH (backward) - causes right turn
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);    
  // Set left motor speed
  analogWrite(ena, 200);
  // Set right motor speed
  analogWrite(enb, 200);
}

// ====================================
// LEFT FUNCTION - Turns robot to the left
// ====================================
void left() {
  // Left motor: in1=LOW, in2=HIGH (backward) - causes left turn
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  // Right motor: in3=HIGH, in4=LOW (forward)
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);    
  // Set left motor speed
  analogWrite(ena, 200);
  // Set right motor speed
  analogWrite(enb, 200);
}

// ====================================
// STOP FUNCTION - Stops all motors completely
// ====================================
void stop() {
  // Set all motor control pins to LOW to stop motors
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);    
  // Set both PWM speeds to 0 (no power)
  analogWrite(ena, 0);
  analogWrite(enb, 0);
}

// ====================================
// HANDLE BLUETOOTH COMMAND FUNCTION - Processes incoming Bluetooth commands
// ====================================
void handleBluetoothCommand(char command) {
  // Switch statement to check incoming command
  switch(command) {
    // Forward command: F or f
    case 'F':
    case 'f':
      forward();
      Serial.println("Moving Forward");
      break;
    // Backward command: B or b
    case 'B':
    case 'b':
      backward();
      Serial.println("Moving Backward");
      break;
    // Right command: R or r
    case 'R':
    case 'r':
      right();
      Serial.println("Turning Right");
      break;
    // Left command: L or l
    case 'L':
    case 'l':
      left();
      Serial.println("Turning Left");
      break;
    // Stop command: S or s
    case 'S':
    case 's':
      stop();
      Serial.println("Stopped");
      break;
    // Unknown command
    default:
      Serial.println("Unknown command");
  }
}

// ====================================
// MAIN LOOP FUNCTION - Continuously checks for Bluetooth commands
// ====================================
void loop() {
  // Check if data is available from Bluetooth module
  if (Serial.available()) {
    // Read the incoming character from Bluetooth
    char command = Serial.read();
    // Process the received command
    handleBluetoothCommand(command);
  }
}