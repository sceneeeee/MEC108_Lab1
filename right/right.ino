#include <AccelStepper.h>

// pulses digital 2 (CLK), direction digital 5 (CCW)
AccelStepper stepper1(1, 2, 5);

const float stepperSpeed = 1000.0;
const long moveSteps = 5000;  // move right a little
bool finished = false;

void setup() {
  pinMode(2, OUTPUT);
  pinMode(5, OUTPUT);

  stepper1.setMaxSpeed(stepperSpeed);
  stepper1.setAcceleration(500);
  stepper1.moveTo(moveSteps);  // +steps: right

  Serial.begin(9600);
  Serial.println("Move right a little...");
}

void loop() {
  if (!finished) {
    stepper1.run();
    if (stepper1.distanceToGo() == 0) {
      finished = true;
      Serial.println("Right move done.");
    }
  }
}
