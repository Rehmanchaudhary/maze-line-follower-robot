/*
  Maze Solver + Line Follower Robot
  ------------------------------------
  Hardware: Arduino Nano V3, L298N Motor Driver, 2x DC Motors,
            4x IR Sensors

  How it works:
  Four IR sensors are arranged across the front of the robot to detect
  the line/wall boundary. The robot follows a left-hand wall-following
  algorithm — it always tries to keep a wall/line on its left side,
  which guarantees it will eventually solve any simply-connected maze
  (one with no isolated "island" walls).

  Sensor layout (adjust order to match your actual wiring):
    Sensor 1 (far left)  -> A0
    Sensor 2 (left)      -> A1
    Sensor 3 (right)     -> A2
    Sensor 4 (far right) -> A3

  Wiring (adjust pins to match your actual build):
    L298N IN1 -> Pin 5   (Left motor direction 1)
    L298N IN2 -> Pin 6   (Left motor direction 2)
    L298N IN3 -> Pin 9   (Right motor direction 1)
    L298N IN4 -> Pin 10  (Right motor direction 2)
    L298N ENA -> Pin 7   (Left motor speed - PWM)
    L298N ENB -> Pin 8   (Right motor speed - PWM)
*/

// IR sensor pins
const int sensorFarLeft = A0;
const int sensorLeft = A1;
const int sensorRight = A2;
const int sensorFarRight = A3;

// Motor direction pins
const int leftMotorPin1 = 5;
const int leftMotorPin2 = 6;
const int rightMotorPin1 = 9;
const int rightMotorPin2 = 10;

// Motor speed (PWM) pins
const int leftMotorSpeed = 7;
const int rightMotorSpeed = 8;

// Threshold to distinguish line/wall from open floor (tune to your sensors)
const int detectThreshold = 500;

int baseSpeed = 150;
int turnSpeed = 100;

void setup() {
  Serial.begin(9600);

  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);
  pinMode(leftMotorSpeed, OUTPUT);
  pinMode(rightMotorSpeed, OUTPUT);
}

void loop() {
  int farLeft = analogRead(sensorFarLeft);
  int left = analogRead(sensorLeft);
  int right = analogRead(sensorRight);
  int farRight = analogRead(sensorFarRight);

  bool wallOnLeft = (farLeft > detectThreshold || left > detectThreshold);
  bool wallOnRight = (farRight > detectThreshold || right > detectThreshold);

  // Left-hand wall-following logic:
  // Priority: keep a wall on the left. If no wall on left, turn left to find one.
  // If wall directly ahead (both sensors triggered), turn right instead.
  if (wallOnLeft && wallOnRight) {
    // Wall ahead on both sides — treat as dead end/front wall, turn right
    turnRight();
  } else if (!wallOnLeft) {
    // No wall on the left — turn left to stay close to it
    turnLeft();
  } else if (wallOnLeft && !wallOnRight) {
    // Wall tracked correctly on the left — go straight
    moveForward();
  } else {
    // Fallback: go straight
    moveForward();
  }
}

void moveForward() {
  digitalWrite(leftMotorPin1, HIGH);
  digitalWrite(leftMotorPin2, LOW);
  digitalWrite(rightMotorPin1, HIGH);
  digitalWrite(rightMotorPin2, LOW);
  setSpeed(baseSpeed, baseSpeed);
}

void turnLeft() {
  digitalWrite(leftMotorPin1, LOW);
  digitalWrite(leftMotorPin2, HIGH);
  digitalWrite(rightMotorPin1, HIGH);
  digitalWrite(rightMotorPin2, LOW);
  setSpeed(turnSpeed, turnSpeed);
}

void turnRight() {
  digitalWrite(leftMotorPin1, HIGH);
  digitalWrite(leftMotorPin2, LOW);
  digitalWrite(rightMotorPin1, LOW);
  digitalWrite(rightMotorPin2, HIGH);
  setSpeed(turnSpeed, turnSpeed);
}

void setSpeed(int leftSpeed, int rightSpeed) {
  analogWrite(leftMotorSpeed, leftSpeed);
  analogWrite(rightMotorSpeed, rightSpeed);
}
