// LEGO LINE FOLLOWER: MOTOR TEST
// An optional check for build Stage 3, before the sensors and wheels go on.
// Runs each motor forward, then backward, one at a time, and repeats.
// Upload with the battery switched off, unplug the USB cable, then switch on.
// Upload line_follower afterwards to drive the robot.
//
// The built-in light shows which test is running:
//   1 flash  = left motor
//   2 flashes = right motor
//   3 flashes = both motors
// Each one runs forward for 2 seconds, stops, then runs backward for 2 seconds.

// MOTOR PINS (same as line_follower)
const int LEFT_A = 5;    // left forward
const int LEFT_B = 6;    // left reverse
const int RIGHT_A = 9;   // right forward
const int RIGHT_B = 10;  // right reverse

// SPEEDS (0-255)
const int TEST_SPEED = 150;   // easy to see with no wheels on
const int START_SPEED = 190;  // short burst to get a stopped motor going
const int KICK_TIME = 75;     // length of that burst, in milliseconds

const int RUN_TIME = 2000;    // how long each direction runs, in milliseconds
const int PAUSE_TIME = 1000;  // stopped time between tests

void setup() {
  pinMode(LEFT_A, OUTPUT);
  pinMode(LEFT_B, OUTPUT);
  pinMode(RIGHT_A, OUTPUT);
  pinMode(RIGHT_B, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  stopMotors();
  delay(2000);  // time to put the robot down after switching on
}

void loop() {
  testMotors(1, true, false);   // left motor
  testMotors(2, false, true);   // right motor
  testMotors(3, true, true);    // both
  delay(2000);                  // longer pause before starting again
}

// Flash the light, then run the chosen motors forward, stop, backward, stop
void testMotors(int flashes, bool useLeft, bool useRight) {
  flash(flashes);

  drive(useLeft, useRight, true);
  delay(RUN_TIME);
  stopMotors();
  delay(PAUSE_TIME);

  drive(useLeft, useRight, false);
  delay(RUN_TIME);
  stopMotors();
  delay(PAUSE_TIME);
}

void drive(bool useLeft, bool useRight, bool forward) {
  // A quick burst to get going, then the test speed
  if (useLeft) setMotor(LEFT_A, LEFT_B, START_SPEED, forward);
  if (useRight) setMotor(RIGHT_A, RIGHT_B, START_SPEED, forward);
  delay(KICK_TIME);
  if (useLeft) setMotor(LEFT_A, LEFT_B, TEST_SPEED, forward);
  if (useRight) setMotor(RIGHT_A, RIGHT_B, TEST_SPEED, forward);
}

void setMotor(int pinA, int pinB, int speed, bool forward) {
  if (forward) {
    analogWrite(pinB, 0);
    analogWrite(pinA, speed);
  } else {
    analogWrite(pinA, 0);
    analogWrite(pinB, speed);
  }
}

void stopMotors() {
  analogWrite(LEFT_A, 0);
  analogWrite(LEFT_B, 0);
  analogWrite(RIGHT_A, 0);
  analogWrite(RIGHT_B, 0);
}

void flash(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(250);
    digitalWrite(LED_BUILTIN, LOW);
    delay(250);
  }
  delay(500);
}
