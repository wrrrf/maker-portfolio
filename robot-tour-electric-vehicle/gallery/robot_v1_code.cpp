#include <Arduino.h>
#line 1 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
#include <AccelStepper.h>
#include <math.h>
#include <LibPrintf.h>

int BUTTONINPIN = 12;

AccelStepper stepper1(4, 2, 3, 4, 5);
AccelStepper stepper2(4, 8, 9, 10, 11);

const int commandsLength = 60;
const int commandsSize = 15;

float targetTime = 18;

// char mainList[commandsLength][commandsSize] = {
//   "move 2"
// };

char mainList[commandsLength][commandsSize] = {
  "move 2",
  "turnLeft",
  "move 0.5",
  "move -0.5",
  "turnLeft",
  "move 2"
  // "turnLeft 1440"

  // "move 4.0 cm",
  // "move 2.67 cm",
  // "turnRight 45",
  // "move -4 cm"
};

int lengthCMDS = sizeof(mainList) / sizeof(mainList[0]);
char buffer[15];
#line 36 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void getCmd(int index);
#line 67 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void stepSteppers();
#line 83 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void moveGrid(float grids);
#line 99 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void run2Rot();
#line 110 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void sumTotSteps();
#line 135 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
float calcSpeed(float timeLeft, float stepsLeft, float distance);
#line 145 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void runCourse();
#line 210 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void reset();
#line 218 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void end();
#line 224 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void setup();
#line 248 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void loop();
#line 36 "/home/_wrf_/Documents/acceloptiz/acceloptiz.ino"
void getCmd (int index) {
  strcpy(buffer, mainList[index]);
}

float stepsPerRotation = 200;
float wheelDiameter = 7.5;
float cmPerGrid = 50;
float cmPerRotation = wheelDiameter * M_PI;
float stepsPerCM = stepsPerRotation / cmPerRotation;
float distanceBetweenWheels = 17;
float rotationOffset = 1440/(1440+60.4) * (1440 - 24.7)/1440 * 1440/(1440-6.84) * 360.0/(360-2) * 1440/(1440 + 28.37);
float stepsPerDegree = (distanceBetweenWheels * M_PI * stepsPerCM / 360.0) * rotationOffset;  //robot degree, not wheel degree

float timeOffset = 5;

// 100.5/100
// 99.5/100   //tt=3

// 100.5/100
// 100/100 //tt=3 freshly cleaned
float offset1 = 100.0/(100+2) * (100/101.5) * 100/100.2;  //factor to multiply the rotation of stepper 1 by
float offset2 = 100.0/(100+2) * (100/101.5) * 100/100.2;  //factor to multiply the rotation of stepper 2 by

float estimatedSteps = 0;

float stepperSpeed = 50;  // default value, in steps/s

float accel = 1000;

// -------------------------movement stuff ---------------------------

void stepSteppers() {
  // assume setMaxSpeed() and setAcceleration() already set BEFORE calling this
  while (stepper1.distanceToGo() != 0 || stepper2.distanceToGo() != 0) {
    // call run() for both as quickly as possible (keeps them in sync)
    stepper1.run();
    stepper2.run();
  }
}

void moveCM(float centimeters, int direction = 1) {  //direction should be either 1 or -1 (1 is forwards)
  float stepsToMove = centimeters * stepsPerCM * direction;
  stepper1.move(stepsToMove * offset1);
  stepper2.move(stepsToMove * offset2);
  stepSteppers();
}

void moveGrid(float grids) {
  moveCM(grids * cmPerGrid);
}

void turnRight(float degrees = 90) {
  stepper1.move(stepsPerDegree * degrees);
  stepper2.move(-1 * stepsPerDegree * degrees);
  stepSteppers();
}

void turnLeft(float degrees = 90) {
  stepper1.move(-1 * stepsPerDegree * degrees);
  stepper2.move(stepsPerDegree * degrees);
  stepSteppers();
}
//calibration
void run2Rot() {
  stepper2.move(2 * stepsPerRotation * offset2);
  stepper1.move(2 * stepsPerRotation * offset1);
  stepSteppers();
  // delay(5000);
  // stepper2.move(2*stepsPerRotation*offset2);
  //stepSteppers();
}

//---------------------------------compilation stuff---------------------------

void sumTotSteps() {
  for (int i = 0; i < lengthCMDS; i++) {
    getCmd(i);
    char *pCmd = strtok(buffer, " ");
    if (strcmp(pCmd, "move") == 0) {
      char *pDistance = strtok(NULL, " ");   // get distance
      char *pRemaining = strtok(NULL, " ");  // get any remainign args
      float distance = abs(strtod(pDistance, NULL));
      if (strcmp(pRemaining, "cm") == 0) {
        estimatedSteps += stepsPerCM * distance;  //convert cm to steps
      } else {
        estimatedSteps += cmPerGrid * stepsPerCM * distance;  //convert grids to steps
      }
    } else if (strcmp(pCmd, "turnLeft") == 0 || strcmp(pCmd, "turnRight") == 0) {
      char *pDegrees = strtok(NULL, "");
      if (pDegrees == NULL) {
        estimatedSteps += stepsPerDegree * 90 * rotationOffset;  // default to 90 degrees;
      } else {
        float degrees = strtod(pDegrees, NULL);
        estimatedSteps += abs(stepsPerDegree * degrees * rotationOffset);
      }
    }
  }
}

float calcSpeed(float timeLeft, float stepsLeft, float distance) {
  float d = abs(distance) * stepsPerCM;
  float time = d / stepsLeft * (timeLeft/1000.0);
  float speed = accel/2 * (time - sqrt(time*time - 4 * d / accel));
  if (isnan(speed)) {
    return 1000.0;
  }
  return speed;
}

void runCourse() {
  float targetTimeMS = (targetTime + timeOffset) * 1000.0;
  float startTime = millis();
  float endTime = startTime + targetTimeMS;
  float currentTime = millis();
  float timeLeft = endTime - currentTime;
  float stepsLeft = estimatedSteps;
  for (int i = 0; i < lengthCMDS; i++) {
    //delay(500);
    currentTime = millis();
    float timeLeft = endTime - currentTime;
    printf("%f\n", timeLeft / 1000.0);
    getCmd(i);
    char *pCmd = strtok(buffer, " ");
    if (strcmp(pCmd, "move") == 0) {
      char *pDistance = strtok(NULL, " ");
      char *pRemaining = strtok(NULL, " ");
      float distance = strtod(pDistance, NULL);
      if (strcmp(pRemaining, "cm") == 0) {
        stepperSpeed = calcSpeed(timeLeft, stepsLeft, distance);
        stepper1.setMaxSpeed(stepperSpeed * offset1);
        stepper2.setMaxSpeed(stepperSpeed * offset2);
        moveCM(distance * 1.0);
        stepsLeft -= abs(stepsPerCM * distance);
      } else {
        stepperSpeed = calcSpeed(timeLeft, stepsLeft, distance * cmPerGrid * 1.0);
        stepper1.setMaxSpeed(stepperSpeed * offset1);
        stepper2.setMaxSpeed(stepperSpeed * offset2);
        moveGrid(distance * 1.0);
        stepsLeft -= abs(cmPerGrid * stepsPerCM * distance);
      }
    } else if (strcmp(pCmd, "turnLeft") == 0) {
      char *pDegrees = strtok(NULL, "");
      if (pDegrees == NULL) {
        stepperSpeed = calcSpeed(timeLeft, stepsLeft, 90 * stepsPerDegree * rotationOffset / stepsPerCM);
        stepper1.setMaxSpeed(stepperSpeed);
        stepper2.setMaxSpeed(stepperSpeed);
        turnLeft();
      } else {
        float degrees = strtod(pDegrees, NULL);
        stepperSpeed = calcSpeed(timeLeft, stepsLeft, degrees * stepsPerDegree * rotationOffset / stepsPerCM);
        stepper1.setMaxSpeed(stepperSpeed);
        stepper2.setMaxSpeed(stepperSpeed);
        turnLeft(degrees);
      }
    } else if (strcmp(pCmd, "turnRight") == 0) {
      char *pDegrees = strtok(NULL, "");
      if (pDegrees == NULL) {
        stepperSpeed = calcSpeed(timeLeft, stepsLeft, 90 * stepsPerDegree * rotationOffset/ stepsPerCM);
        stepper1.setMaxSpeed(stepperSpeed);
        stepper2.setMaxSpeed(stepperSpeed);
        turnRight();
      } else {
        float degrees = strtod(pDegrees, NULL);
        stepperSpeed = calcSpeed(timeLeft, stepsLeft, degrees * stepsPerDegree * rotationOffset/ stepsPerCM);
        stepper1.setMaxSpeed(stepperSpeed);
        stepper2.setMaxSpeed(stepperSpeed);
        turnRight(degrees);
      }
    }
  }

}

// --------------------------------robot stuff------------------------------
void reset() {
  digitalWrite(6, HIGH);
  stepper1.setSpeed(50);
  stepper2.setSpeed(50);
  stepper1.setAcceleration(accel * offset1);
  stepper2.setAcceleration(accel * offset2);
}

void end() {
  digitalWrite(6, LOW);
  stepper1.disableOutputs();
  stepper2.disableOutputs();
}

void setup() {
  stepper1.setMaxSpeed(1000);
  stepper2.setMaxSpeed(1000);
  Serial.begin(9600);

  pinMode(BUTTONINPIN, INPUT);
  // while (digitalRead(6) != HIGH) {
  // }
  // reset();
  // runCourse();
  // end();
  // while (true) {
  //   if (digitalRead(6) == HIGH) { // if button is pressed, do stuff
  //     reset();
  //     runCourse();
  //     end();
  //   }
  // }
  // stepper1.move(1);
  // stepper2.move(1);
  // stepSteppers();
  sumTotSteps();
}

void loop() {
  if (digitalRead(12) == HIGH) {  // if button is pressed, do stuff
    delay(1000);
    reset();
    runCourse();
    // stepper1.move(10);
    // stepper2.move(10);
    // stepSteppers();
    end();
  }
}

