#include "Drive.h"
#include "Servo.h"
#include "Sensors.h"
#include "Logic.h"
#include "LED.h"

/////////////////////////////////////////////SETUP////////////////////////////////////////////////////

int count = 1;
int previous_block_num = 6;
char previously_moved_direction = '0';
bool localized = false;

void print_map() {
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 8; col++) {
      Serial.print(possible_locations[row][col]);
      Serial.print(", ");
    }
    Serial.println();
  }
  Serial.println();
  delay(3000);
}

void setup() {



  Serial.begin(115200);

  //////////SERVO SETUP ////////////////////////////////////////

  myservo.attach(servoPin);  // sets up the gripper servo

  ///////////// MOTOR SETUP ///////////////////////////////////
  // Set motor pins
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);  // Motor A (rear)
  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);  // Motor B (left)
  pinMode(enC, OUTPUT);
  pinMode(in5, OUTPUT);
  pinMode(in6, OUTPUT);  // Motor C (right)
  stopMotors();          // hold for safety


  ///////SENSOR SETUP/////////////////////////////////////////


  // WIRE.begin();


  // wait until serial port opens for native USB devices
  while (!Serial) { delay(1); }

  pinMode(A0, OUTPUT);
  pinMode(A1, OUTPUT);
  pinMode(A2, OUTPUT);
  pinMode(A3, OUTPUT);
  pinMode(A4, OUTPUT);
  pinMode(A5, OUTPUT);
  pinMode(A6, OUTPUT);

  Serial.println(F("Shutdown pins inited..."));

  digitalWrite(A0, LOW);
  digitalWrite(A1, LOW);
  digitalWrite(A2, LOW);
  digitalWrite(A3, LOW);
  digitalWrite(A4, LOW);
  digitalWrite(A5, LOW);
  digitalWrite(A6, LOW);

  Serial.println(F("Both in reset mode...(pins are low)"));

  Serial.println(F("Starting..."));
  setID();





  /////////////LOGIC START HERE ////////////////////////////////////////////////////

  // initial setup
  Serial.println("getting_orthogonal");
  get_facing_orthogonal();
  get_centered();
  get_facing_orthogonal();
  int current_block_num = determine_block_num();
  blinkLED(current_block_num);
  delay(500);
  Serial.print("block number: ");
  Serial.println(current_block_num);
  update_posible_locations(current_block_num, previous_block_num, count);
  previous_block_num = current_block_num;

  // Localization Loop
  while (localized == false) {

    char direction = get_movement_direction(previously_moved_direction);
    face_forward_in_direction(direction);

    // Checks if we're localized yet
    localized = is_localized(count);
    if (localized == true) {
      face_north(count, direction);
      for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 8; col++) {
          if (possible_locations[row][col] == count) {
            blinkLED(row+1);
            delay(1000);
            blinkLED(col+1);
          }
        }
      }
      // blinkLED_location(count);
      break;
    }
  
    // Does the moving
    Serial.println("Move now");
    move('F', 12);
    //previously_moved_direction = direction;

    // Does the Adjusting
    get_facing_orthogonal();
    get_centered();
    get_facing_orthogonal();

    // Does the localizing
    current_block_num = determine_block_num();
    blinkLED(current_block_num);
    delay(500);
    update_posible_locations(current_block_num, previous_block_num, count);
    previous_block_num = current_block_num;

    // Checks if we're localized yet
    // localized = is_localized(count);
    // if (localized == true) {
    //   face_north(count, direction);
    //   for (int row = 0; row < 4; row++) {
    //     for (int col = 0; col < 8; col++) {
    //       if (possible_locations[row][col] == count) {
    //         blinkLED(row+1);
    //         delay(1000);
    //         blinkLED(col+1);
    //       }
    //     }
    //   }
    //   // blinkLED_location(count);
    // }
    count += 1;
  }

  // // GETTING TO LOADING ZONE ONCE LOCALIZED 
  // int y_coordinate, x_coordinate;
  // localized_position = get_localized_position2(count, y_coordinate, x_coordinate)
  // y_coordinate = localized_position[0] //idk why this is going orange
  // x_coordinate = localized_position[1]


}



void loop() {
  // blinkLED(3);
  // get_facing_orthogonal();
  // get_centered();
  // get_facing_orthogonal();
  // move('F', 12);

  // int current_block_num = determine_block_num();
  // Serial.println(current_block_num);
  // char dir;
  // dir = get_movement_direction('0');
  // move_1_block(dir);
  // delay(2000);


  // update_posible_locations(3, 6, 1);
  // get_movement_direction(0);
  // print_map();
  // Serial.println(is_localized(1));
  // update_posible_locations(1, 3, 1);
  // print_map();
  // Serial.println(is_localized(2));
  // update_posible_locations(2, 1, 2);
  // print_map();
  // Serial.println(is_localized(3));
  // update_posible_locations(2, 2, 3);
  // print_map();
  // Serial.println(is_localized(4));
  // update_posible_locations(4, 2, 4);
  // print_map();
  // Serial.println(is_localized(5));
  // delay(10000);


  // closeGripper();
  // openGripper();
  // Forwards(12);
  // Back(12);
  // Right(12);
  // Left(12);
  // rotateCW(90);
  // rotateCCW(90);
  // rotateCW(10);
  // rotateCCW(10);
  // brakeMotors();
  // delay(brakeTime);

  // stopMotors();
  // delay(1000);
}



///////////////////////////////////////////////////////////////MAIN LOOP /////////////////////////////////////////////////////////////////////////
