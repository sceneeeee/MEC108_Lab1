#include <AccelStepper.h>

#define limitSwitch 9


//pulses digital 2 (CLK), direction digital 5 (CCW)
AccelStepper stepper1(1, 2, 5);

float stepperSpeed = 100;


void setup() {
  // put your setup code here, to run once:
  pinMode(limitSwitch, INPUT_PULLUP);
  pinMode(2, OUTPUT);
  pinMode(5, OUTPUT);

  
  stepper1.setMaxSpeed(1000);
  stepper1.setSpeed(stepperSpeed);
 
  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:
  
  {

     Serial.println(stepperSpeed);
 

  }
}
