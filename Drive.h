#include <math.h>
#include <Servo.h>

//CALIBRATION VARIABLES
// --------------------------------------------------------

// === Corrected geometry angles ===
const float angA = 180.0;  // Rear
const float angB = 300.0;  // Left
const float angC = 60.0;   // Right


// Precompute wheel angles in radians
const float rA = radians(angA);
const float rB = radians(angB);
const float rC = radians(angC);


// === Motor calibration weights ===
float weightA = 0.65;
float weightB = 1.03;
float weightC = 0.88;


// === Base motion settings ===
int baseSpeed = 120;


// Base timings (calibrated for speed 120)
const float baseMoveTimeVertical = 700;    // 12in distance forwards and back
const float baseMoveTimeHorizontal = 1050;  // 12in distance left and right
const float baseRotateTime = 500;          // 180 deg spin
const float baseBrakeTime = 3000;          // NOT SURE WHAT THIS IS


// Scale timings based on speed
float speedScale = 180.0 / baseSpeed;
float moveTimeVert = baseMoveTimeVertical * speedScale;
float moveTimeHori = baseMoveTimeHorizontal * speedScale;
float rotateTime = baseRotateTime * speedScale;
float brakeTime = baseBrakeTime * speedScale;

// --------------------------------------------------------


/*
  3-WHEEL OMNI DRIVE
  Motor A = Rear wheel  @ 180°
  Motor B = Left wheel  @ 300°
  Motor C = Right wheel @ 60°
*/


// --- Motor A Pins (L298N) ---  Rear wheel @ 180°
const int enA = 11;
const int in1 = 12;
const int in2 = 13;


// --- Motor B Pins (L298N) ---  Left wheel @ 300°
const int enB = 5;
const int in3 = 7;
const int in4 = 6;


// --- Motor C Pins (L298N) ---  Right wheel @ 60°
const int enC = 10;
const int in5 = 9;
const int in6 = 4;


//DRIVE MOTOR FUNCTIONS //////////////////////////////////////////////

void motorSet(int in1, int in2, int en, float power) {
  power = constrain(power, -255, 255);


  if (power > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(en, power);
  } else if (power < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(en, -power);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(en, 0);
  }
}

void stopMotors() {
  motorSet(in1, in2, enA, 0);
  motorSet(in3, in4, enB, 0);
  motorSet(in5, in6, enC, 0);
}

void brakeMotors() {  // Safe active brake
  digitalWrite(in1, HIGH);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, HIGH);
  digitalWrite(in5, HIGH);
  digitalWrite(in6, HIGH);
  delay(50);  // short brake pulse (safe)
  stopMotors();
}

void drive(float Vx, float Vy, float omega) {  // Omni kinematics for 3 wheels


  // Correct wheel equations
  float vA = (-Vx * sin(rA)) + (Vy * cos(rA)) + omega;
  float vB = (-Vx * sin(rB)) + (Vy * cos(rB)) + omega;
  float vC = (-Vx * sin(rC)) + (Vy * cos(rC)) + omega;


  // Normalize to ±1
  float maxV = max(max(abs(vA), abs(vB)), abs(vC));
  if (maxV > 1.0) {
    vA /= maxV;
    vB /= maxV;
    vC /= maxV;
  }


  // Apply motor calibration weights
  vA *= weightA;
  vB *= weightB;
  vC *= weightC;


  // Output final motor signals
  motorSet(in1, in2, enA, vA * baseSpeed);
  motorSet(in3, in4, enB, vB * baseSpeed);
  motorSet(in5, in6, enC, vC * baseSpeed);
}

void moveFor(float Vx, float Vy, float omega, unsigned long duration) {
  drive(Vx, Vy, omega);
  delay(duration);
  stopMotors();
  delay(500);
}

void Forwards(float distance) {  // moves robot by a certain distance (inches)
  // moveTimeVert is set for 12in distance
  moveFor(1, 0, 0, moveTimeVert / 12 * distance);
}

void Back(float distance) {
  moveFor(-1, 0, 0, moveTimeVert / 12 * distance);
}

void Right(float distance) {
  moveFor(0, 1, 0, moveTimeHori / 12 * distance);
}

void Left(float distance) {
  moveFor(0, -1, 0, moveTimeHori / 12 * distance);
}

// void move_1_block(char direction) {
//   if (direction == 'F'){
//     Forwards(12);
//   }
//   else if (direction == 'B'){
//     Back(12);
//   }
//   else if (direction == 'L'){
//     Left(12);
//   }
//   else if (direction == 'R'){
//     Right(12);
//   }

// }

void move(char direction, float distance) {
  if (direction == 'F'){
    Forwards(distance);
  }
  else if (direction == 'B'){
    Back(distance);
  }
  else if (direction == 'L'){
    Left(distance);
  }
  else if (direction == 'R'){
    Right(distance);
  }

}

void rotateCW(float degrees) {  // rotates robot by certain angle (deg)
  // rotateTime is set for 180 deg rotation
  moveFor(0, 0, 1, rotateTime / 180.0 * degrees);
}
void rotateCCW(float degrees) {
  moveFor(0, 0, -1, rotateTime / 180.0 * degrees);
}





//TEST NOT NEEDED
/*
void fullSystemTest() {
  openGripper();
  delay(2000);
  closeGripper();
  delay(2000);
  Forwards(12);
  Back(12);
  Right(12);
  Left(12);
  rotateCW(90);
  rotateCCW(90);
  rotateCW(30);
  rotateCCW(30);
  brakeMotors();
  delay(brakeTime);
  stopMotors();
  delay(1000);
}



void loop() {
  fullSystemTest();
}

*/

