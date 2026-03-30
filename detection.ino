#include <Servo.h>

// Ultrasonic pins
#define trigPin 2
#define echoPin 3

// Motor pins
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11

// Speed control
#define EN1 5
#define EN2 6

// Servo
#define SERVO_PIN 4

Servo myServo;

long duration;
int distance;

// Your calibrated angles
int CENTER_ANGLE = 90;
int LEFT_ANGLE = 0;
int RIGHT_ANGLE = 180;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(EN1, OUTPUT);
  pinMode(EN2, OUTPUT);

  // Speed (tune if needed)
  analogWrite(EN1, 190);
  analogWrite(EN2, 160);

  myServo.attach(SERVO_PIN);
  myServo.write(CENTER_ANGLE);
  delay(1000);
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);
  int dist = duration * 0.034 / 2;

  if (dist == 0 || dist > 300) dist = 300;
  return dist;
}

void forward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void backward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopBot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void loop() {

  // Look forward
  myServo.write(CENTER_ANGLE);
  delay(200);

  distance = getDistance();

  if (distance > 40) {
    forward();
  } else {
    stopBot();
    delay(200);

    // Move back slightly
    backward();
    delay(300);

    stopBot();
    delay(200);

    // Look LEFT
    myServo.write(LEFT_ANGLE);
    delay(400);
    int leftDist = getDistance();

    // Look RIGHT
    myServo.write(RIGHT_ANGLE);
    delay(400);
    int rightDist = getDistance();

    // Return center
    myServo.write(CENTER_ANGLE);
    delay(200);

    // Decide best direction
    if (leftDist > rightDist) {
      turnLeft();
      delay(400);
    } else {
      turnRight();
      delay(400);
    }
  }
}