#include <AccelStepper.h>

#define limitSwitch 9

// pulses digital 2 (CLK), direction digital 5 (CCW)
AccelStepper stepper1(1, 2, 5);

const float moveSpeed = 1000.0;
const long leftSteps = 5000;

enum MotionState {
  MOVING_RIGHT,
  WAITING_AFTER_SENSOR,
  MOVING_LEFT_5000,
  STOPPED
};

MotionState motionState = MOVING_RIGHT;

void setup() {
  pinMode(limitSwitch, INPUT_PULLUP);
  pinMode(2, OUTPUT);
  pinMode(5, OUTPUT);

  stepper1.setMaxSpeed(moveSpeed);
  stepper1.setAcceleration(500);
  stepper1.setSpeed(moveSpeed);   // +speed: right

  Serial.begin(9600);
  Serial.println("Moving right...");
}

void loop() {
  if (motionState == MOVING_RIGHT) {
    if (digitalRead(limitSwitch) == HIGH) {
      stepper1.runSpeed();
    } else {
      stepper1.setCurrentPosition(0);  // sensor position is zero
      stepper1.setSpeed(0);
      motionState = WAITING_AFTER_SENSOR;
      Serial.println("Sensor hit, stop then delay 1 second...");
    }
  } else if (motionState == WAITING_AFTER_SENSOR) {
    delay(1000);
    stepper1.moveTo(-leftSteps);   // move left 5000 steps
    motionState = MOVING_LEFT_5000;
    Serial.println("Moving left 5000 steps...");
  } else if (motionState == MOVING_LEFT_5000) {
    stepper1.run();
    if (stepper1.distanceToGo() == 0) {
      stepper1.setSpeed(0);
      motionState = STOPPED;
      Serial.println("Left 5000 steps done, stopped.");
    }
  } else if (motionState == STOPPED) {
    // Do nothing.
  }
}
