#include<Servo.h>

 int trigPin1 = 2;
 int echoPin1 = 3;
 int redLedPin1 = 5;
 int greenLedPin1 = 6;
 int servoPin1 = 9;
//-------------------------------------------------------------------------------------------------------------
 int trigPin2 = 12;
 int echoPin2 = 13;
 int servoPin2 = 11;
//-------------------------------------------------------------------------------------------------------
 int ldrPin = A0;          
 int ldrLedPin = 10;       
 int ldrThreshold = 600;   
//-------------------------------------------------------------------------------------------------------------
 int SERVO1_CLOSED = 90;
 int SERVO1_OPEN = 180;
//-----------------------------------------------------------------------------------------------
 int SERVO2_CLOSED = 90;   
 int SERVO2_OPEN = 0;      
//-----------------------------------------------------------------------------------------------------
 int maxDistance = 13;
 unsigned long waitDelay = 5000; 
//---------------------------------------------------------------------------------
Servo myServo1;
bool isGateOpen1 = false;
unsigned long lastTimeDetected1 = 0;

Servo myServo2;
bool isGateOpen2 = false;
unsigned long lastTimeDetected2 = 0;
//----------------------------------------------------------------------------
int readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 10000); 
  if (duration == 0) return 0;
  
  return duration * 0.034 / 2;
}

void setup() {
Serial.begin(9600);

pinMode(ldrPin, INPUT_PULLUP);
pinMode(trigPin1, OUTPUT);
pinMode(echoPin1, INPUT);
pinMode(redLedPin1, OUTPUT);
pinMode(greenLedPin1, OUTPUT);
myServo1.attach(servoPin1);
myServo1.write(SERVO1_CLOSED);
digitalWrite(redLedPin1, HIGH);
digitalWrite(greenLedPin1, LOW);
pinMode(ldrLedPin, OUTPUT);
//-------------------------------------------------------------------------------------
pinMode(trigPin2, OUTPUT);
pinMode(echoPin2, INPUT);
myServo2.attach(servoPin2);
myServo2.write(SERVO2_CLOSED);
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  if (ldrValue > ldrThreshold) {
    digitalWrite(ldrLedPin, HIGH); 
  } else {
    digitalWrite(ldrLedPin, LOW);   
  }
//--------------------------------------------------------------------------------
  int dist1 = readDistance(trigPin1, echoPin1);
  if (dist1 > 0 && dist1 <= maxDistance) {             //13سم
    lastTimeDetected1 = millis();
    if (!isGateOpen1) {
      myServo1.write(SERVO1_OPEN);
      digitalWrite(redLedPin1, LOW);
      digitalWrite(greenLedPin1, HIGH);
      isGateOpen1 = true;
      
    }
  }

  if (isGateOpen1 && (millis() - lastTimeDetected1 >= waitDelay)) {
    myServo1.write(SERVO1_CLOSED);
    digitalWrite(redLedPin1, HIGH);
    digitalWrite(greenLedPin1, LOW);
    isGateOpen1 = false;
    
  }

  delay(20);
//--------------------------------------------------------------------------------------------------------
  int dist2 = readDistance(trigPin2, echoPin2);

  if (dist2 > 0 && dist2 <= maxDistance) {
    lastTimeDetected2 = millis();
    if (!isGateOpen2) {
      myServo2.write(SERVO2_OPEN); 
      isGateOpen2 = true;
      Serial.print("Gate 2 OPEN | Dist: "); Serial.println(dist2);
    }
  }

  if (isGateOpen2 && (millis() - lastTimeDetected2 >= waitDelay)) {
    myServo2.write(SERVO2_CLOSED);
    isGateOpen2 = false;
    
  }

  delay(20);
}