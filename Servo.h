/*
  SERVO MOTOR FOR GRIPPER
*/

Servo myservo;  // create servo object to control gripper
const int servoPin = 2;
int servoPos = 0;  // variable to store the servo position
// --------------------------------------------------------




//SERVO MOTOR FUNCTIONS
// --------------------------------------------------------


void openGripper() {
  for (servoPos = 0; servoPos <= 130; servoPos += 1) {  // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    myservo.write(servoPos);  // tell servo to go to position in variable 'pos'
    delay(15);                // waits 15ms for the servo to reach the position
  }
}

void closeGripper() {
  for (servoPos = 130; servoPos >= 0; servoPos -= 1) {  // goes from 180 degrees to 0 degrees
    myservo.write(servoPos);                            // tell servo to go to position in variable 'pos'
    delay(15);                                          // waits 15ms for the servo to reach the position
  }
}
