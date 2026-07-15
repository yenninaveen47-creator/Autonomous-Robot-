
Arduino Uno code:-

#include <Servo.h>

#define ENA 5
#define IN1 6
#define IN2 7
#define ENB 9
#define IN3 10
#define IN4 11

#define TRIG 2
#define ECHO 3

#define IR_LEFT A0
#define IR_RIGHT A1

#define OBJECT_SENSOR A2

int mode = 1;   // 1 = Obstacle, 2 = Line, 3 = Object

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);
  pinMode(OBJECT_SENSOR, INPUT);

  Serial.begin(9600);
}

void loop() {

  if (mode == 1)
    obstacleMode();
  else if (mode == 2)
    lineMode();
  else if (mode == 3)
    objectMode();
}

long distanceCM() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH);
  return duration * 0.034 / 2;
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void obstacleMode() {
  long d = distanceCM();

  if (d < 20) {
    stopRobot();
    delay(300);
    right();
    delay(500);
  } else {
    forward();
  }
}

void lineMode() {
  int L = digitalRead(IR_LEFT);
  int R = digitalRead(IR_RIGHT);

  if (L == 0 && R == 0)
    forward();
  else if (L == 0 && R == 1)
    left();
  else if (L == 1 && R == 0)
    right();
  else
    stopRobot();
}

void objectMode() {
  int obj = digitalRead(OBJECT_SENSOR);

  if (obj == LOW) {
    stopRobot();
    Serial.println("Object Detected");
  } else {
    forward();
  }
}