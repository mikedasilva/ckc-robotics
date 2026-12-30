
// LEGO LINE FOLLOWER: MAIN VERSION
// When turning, the inside wheel stops and the outside wheel keeps going.
// ../line_follower_reverse_turn is identical except that it runs the
// inside wheel backward for sharper turns. Same wiring for both.

// SENSOR PINS
const int LEFT_SENSOR = 3;
const int RIGHT_SENSOR = 2;

// MOTOR PINS
const int LEFT_A = 5;
const int LEFT_B = 6;
const int RIGHT_A = 9;
const int RIGHT_B = 10;

// SPEEDS (0-255)
const int RUN_SPEED = 70;
const int START_SPEED = 190;
const int KICK_TIME = 75;

// SENSOR STATES
const int BLACK = LOW;
const int WHITE = HIGH;

// MOTOR STATE TRACKING
int leftSpeed = 0;
int rightSpeed = 0;

void setup() {
  pinMode(LEFT_SENSOR, INPUT_PULLUP);
  pinMode(RIGHT_SENSOR, INPUT_PULLUP);

  pinMode(LEFT_A, OUTPUT);
  pinMode(LEFT_B, OUTPUT);
  pinMode(RIGHT_A, OUTPUT);
  pinMode(RIGHT_B, OUTPUT);

  pinMode(LED_BUILTIN, OUTPUT);

  stopMotors();

  // Flash LED three times to identify resets
  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(100);
    digitalWrite(LED_BUILTIN, LOW);
    delay(100);
  }
}

void loop() {
  int left = readStable(LEFT_SENSOR);
  int right = readStable(RIGHT_SENSOR);

  if (left == BLACK && right == WHITE) {
    turnLeft();
  }
  else if (left == WHITE && right == BLACK) {
    turnRight();
  }
  else {
    forward();
  }
}

// Majority vote from 5 sensor readings
int readStable(int pin) {
  int total = 0;

  for (int i = 0; i < 5; i++) {
    total += digitalRead(pin);
    delay(1);
  }

  return total >= 3 ? HIGH : LOW;
}

// Forward-only motor control
void setMotor(int pinA, int pinB,
              int speed, int &lastSpeed) {

  speed = constrain(speed, 0, 255);

  // Stop motor completely
  if (speed == 0) {
    analogWrite(pinA, 0);
    analogWrite(pinB, 0);

    lastSpeed = 0;
    return;
  }

  // Ensure reverse output is disabled
  analogWrite(pinB, 0);

  // Apply kickstart only when starting
  // from a stopped state
  if (lastSpeed == 0) {
    analogWrite(pinA, max(START_SPEED, speed));
    delay(KICK_TIME);
  }

  // Apply normal running speed
  analogWrite(pinA, speed);

  lastSpeed = speed;
}

// LEFT MOTOR
void setLeftMotor(int speed) {
  setMotor(LEFT_A, LEFT_B, speed, leftSpeed);
}

// RIGHT MOTOR
void setRightMotor(int speed) {
  setMotor(RIGHT_A, RIGHT_B, speed, rightSpeed);
}

// MOVE FORWARD
void forward() {
  setLeftMotor(RUN_SPEED);
  setRightMotor(RUN_SPEED);
}

// TURN LEFT
void turnLeft() {
  setLeftMotor(0);
  setRightMotor(RUN_SPEED);
}

// TURN RIGHT
void turnRight() {
  setRightMotor(0);
  setLeftMotor(RUN_SPEED);
}

// STOP BOTH MOTORS
void stopMotors() {
  setLeftMotor(0);
  setRightMotor(0);
}
