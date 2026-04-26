#include <AccelStepper.h>

#define limitSwitch 9

// pulses digital 2 (CLK), direction digital 5 (CCW)
AccelStepper stepper1(1, 2, 5);

const float moveSpeed = 1000.0;
const unsigned long pauseTimeMs = 1000;
const unsigned long leftRunTimeMs = 2000;

enum MotionState {
  MOVING_RIGHT,
  PAUSING_AFTER_SENSOR,
  MOVING_LEFT_FOR_TIME,
  STOPPED
};

MotionState motionState = MOVING_RIGHT;
unsigned long pauseStartMs = 0;
unsigned long leftStartMs = 0;

void setup() {
  pinMode(limitSwitch, INPUT_PULLUP);
  pinMode(2, OUTPUT);
  pinMode(5, OUTPUT);

  stepper1.setMaxSpeed(moveSpeed);
  stepper1.setSpeed(moveSpeed);   // +speed: right

  Serial.begin(9600);
  Serial.println("Moving right...");
}

void loop() {
  // State 1: move to the right until the limit switch is triggered.
  if (motionState == MOVING_RIGHT) {

    // If the switch is not triggered, keep moving right at constant speed.
    if (digitalRead(limitSwitch) == HIGH) {
      stepper1.runSpeed();

    } else {
      // If the switch is triggered, stop moving and start the pause timer.
      pauseStartMs = millis();
      motionState = PAUSING_AFTER_SENSOR;
      stepper1.setSpeed(0);
      Serial.println("Sensor hit, pausing 1 second...");
    }

  // State 2: pause for 1 second after hitting the sensor.
  } else if (motionState == PAUSING_AFTER_SENSOR) {

    // When the pause time is finished, reverse direction and start moving left.
    if (millis() - pauseStartMs >= pauseTimeMs) {
      stepper1.setSpeed(-moveSpeed);  // Negative speed means moving left.
      leftStartMs = millis();         // Record the start time of left movement.
      motionState = MOVING_LEFT_FOR_TIME;
      Serial.println("Moving left for 2 seconds...");
    }

  // State 3: move left for a fixed amount of time.
  } else if (motionState == MOVING_LEFT_FOR_TIME) {

    // Keep moving left at constant speed.
    stepper1.runSpeed();

    // Stop after the preset left movement time has elapsed.
    if (millis() - leftStartMs >= leftRunTimeMs) {
      stepper1.setSpeed(0);
      motionState = STOPPED;
      Serial.println("Left run finished, stopped.");
    }

  // State 4: final stop state.
  } else if (motionState == STOPPED) {
    // Do nothing here. The motor remains stopped.
  }
}
