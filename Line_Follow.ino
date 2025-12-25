#define IR_SENSOR_RIGHT 11
#define IR_SENSOR_MIDDLE 3
#define IR_SENSOR_LEFT 12

#define MOTOR_SPEED 150   // Base speed
#define Kp 60             // Proportional gain for steering correction

// Right motor pins
int enableRightMotor = 6;
int rightMotorPin1 = 7;
int rightMotorPin2 = 8;

// Left motor pins
int enableLeftMotor = 5;
int leftMotorPin1 = 9;
int leftMotorPin2 = 10;

// To remember last error for line-loss recovery
int lastError = 0;

void setup() {
  // Adjust PWM frequency for smoother motor control
  TCCR0B = TCCR0B & B11111000 | B00000010;

  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);

  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_MIDDLE, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);

  rotateMotor(0, 0); // start stopped
}

void loop() {
  // Read sensors
  int L = digitalRead(IR_SENSOR_LEFT);    // 1 = black, 0 = ground
  int M = digitalRead(IR_SENSOR_MIDDLE);
  int R = digitalRead(IR_SENSOR_RIGHT);

  // --- Proportional error calculation
  // Left black = -1, Middle black = 0, Right black = +1
  int error = 0;

  if (L == 1) error -= 1;
  if (R == 1) error += 1;
  if (M == 1) error = error / 2;

  // --- Line-loss recovery
  if (L == 0 && M == 0 && R == 0) {
    // Continue turning in the last known direction
    error = lastError;
  } else {
    // Update lastError only when line is detected
    lastError = error;
  }

  // --- Calculate motor speeds
  int rightSpeed = MOTOR_SPEED - Kp * error;
  int leftSpeed  = MOTOR_SPEED + Kp * error;

  // Constrain speeds to 0-255
  rightSpeed = constrain(rightSpeed, 0, 255);
  leftSpeed  = constrain(leftSpeed, 0, 255);

  rotateMotor(rightSpeed, leftSpeed);
}

// --- Smooth motor rotation
void rotateMotor(int rightMotorSpeed, int leftMotorSpeed) {
  // Right motor
  if (rightMotorSpeed < 0) {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, HIGH);
  } else if (rightMotorSpeed > 0) {
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);
  } else {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, LOW);
  }

  // Left motor
  if (leftMotorSpeed < 0) {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, HIGH);
  } else if (leftMotorSpeed > 0) {
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);
  } else {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, LOW);
  }

  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));
}
