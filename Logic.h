

//#include <utility>
//////////////////////////////////////////////// GLOBAL VARIABLES ////////////////////////////////////////////

int possible_locations[4][8] = {
  { 1, 1, 1, 1, 0, 1, 0, 1 },
  { 1, 1, 0, 1, 1, 1, 1, 1 },
  { 1, 0, 1, 0, 0, 1, 0, 1 },
  { 1, 1, 1, 1, 1, 1, 0, 1 }

};

int post_LZ_possible_locations[4][8] = {
  { 1, 1, 1, 1, 0, 1, 0, 1 },
  { 1, 1, 0, 1, 1, 1, 1, 1 },
  { 1, 0, 1, 0, 0, 1, 0, 1 },
  { 1, 1, 1, 1, 1, 1, 0, 1 }

};

int block_values[4][8] = {
  { 5, 1, 2, 5, 0, 3, 0, 3 },
  { 1, 5, 0, 5, 2, 4, 2, 1 },
  { 2, 0, 3, 0, 0, 2, 0, 2 },
  { 5, 2, 1, 2, 2, 5, 0, 3 }

};

char route_to_LZ[4][8] = {
  { 'g', 'g', 'g', 'l', '-', 'd', '-', 'd' },
  { 'g', 'g', '-', 'u', 'l', 'l', 'l', 'l' },
  { 'g', '-', 'd', '-', '-', 'd', '-', 'u' },
  { 'u', 'l', 'l', 'l', 'l', 'l', '-', 'u' }
};

char route_to_B1[4][8] = {
  { 'r', 'r', 'r', 'd', '-', 'g', '-', 'd' },
  { 'd', 'u', '-', 'r', 'r', 'u', 'l', 'l' },
  { 'd', '-', 'd', '-', '-', 'u', '-', 'u' },
  { 'r', 'r', 'r', 'r', 'r', 'u', '-', 'u' }
};

char route_to_B2[4][8] = {
  { 'r', 'r', 'r', 'd', '-', 'd', '-', 'g' },
  { 'u', 'u', '-', 'r', 'r', 'r', 'r', 'u' },
  { 'd', '-', 'd', '-', '-', 'u', '-', 'u' },
  { 'r', 'r', 'r', 'r', 'r', 'r', '-', 'u' }
};

char route_to_B3[4][8] = {
  { 'd', 'd', 'r', 'd', '-', 'd', '-', 'd' },
  { 'd', 'l', '-', 'r', 'r', 'd', 'l', 'l' },
  { 'd', '-', 'g', '-', '-', 'd', '-', 'u' },
  { 'r', 'r', 'u', 'l', 'l', 'l', '-', 'u' }
};

char route_to_B4[4][8] = {
  { 'r', 'r', 'r', 'd', '-', 'd', '-', 'd' },
  { 'd', 'l', '-', 'r', 'r', 'r', 'r', 'd' },
  { 'd', '-', 'd', '-', '-', 'u', '-', 'd' },
  { 'r', 'r', 'r', 'r', 'r', 'u', '-', 'g' }
};





////////////////////////////////////////////////////FUNCTIONS///////////////////////////////////////////////////////


void follow_arrows(char route[4][8], int x, int y){

  // this function assumes that you are already facing north and that you are ready to go to your 
  // takes in your route, and your starting x and y coordinates

  char initial_direction = route[y][x];

  if (initial_direction == "u"){
    Forwards(12);
    y += 1;
  }

  else if (initial_direction == "d"){
    rotateCW(180);
    Forwards(12);
    y -= 1;
  }

  else if (initial_direction == "l"){
    rotateCCW(90);
    Forwards(12);
    x -= 1;
  }
  
  else if (initial_direction == "r"){
    rotateCW(90);
    Forwards(12);
    x += 1;
  }

  char next_direction = route[y][x];
  char previous_direction = initial_direction;

  while (next_direction != 'g'){

    // Continue in  Same Direciton
    if (next_direction == previous_direction){
      Forwards(12);

      if (next_direction == 'r'){
        x += 1;
      }
      else if (next_direction == 'l'){
        x -= 1;
      }
      else if (next_direction == 'd'){
        y -= 1;
      }
      else if (next_direction == 'u'){
        y += 1;
      }
    }

    // Change Directions

    //else if (previous_direction == 'u' && next_direction == 'd'){
    //  pass
    //}
    else if (previous_direction == 'u' && next_direction == 'l'){
      rotateCCW(90);
      Forwards(12);
      x -= 1;
    }
    else if (previous_direction == 'u' && next_direction == 'r'){
      rotateCW(90);
      Forwards(12);
      x += 1;
    }
    //else if (previous_direction == 'd' && next_direction == 'u'){
    //  pass
    //}
    else if (previous_direction == 'd' && next_direction == 'l'){
      rotateCW(90);
      Forwards(12);
      x -= 1;
    }
    else if (previous_direction == 'd' && next_direction == 'r'){
      rotateCCW(90);
      Forwards(12);
      x += 1;
    }
    //else if (previous_direction == 'l' && next_direction == 'r'){
    //  pass
    //}
    else if (previous_direction == 'l' && next_direction == 'u'){
      rotateCCW(90);
      Forwards(12);
      y += 1;
    }
    else if (previous_direction == 'l' && next_direction == 'd'){
      rotateCW(90);
      Forwards(12);
      y -= 1;
    }
    //    else if (previous_direction == 'r' && next_direction == 'l'){
    //  pass
    //}
    else if (previous_direction == 'r' && next_direction == 'u'){
      rotateCW(90);
      Forwards(12);
      y -= 1;
    }
    else if (previous_direction == 'r' && next_direction == 'd'){
      rotateCW(90);
      Forwards(12);
      y -= 1;
    }

    char previous_direction = next_direction;
    char next_direction = route[y][x];
  }
    

}

void face_forward_in_direction(int direction) {

  if (direction == 'R'){
    rotateCW(90);
  }
  else if (direction == 'L'){
    rotateCCW(90);
  }
  else if (direction == 'B'){
    rotateCCW(180);
  }
  
}

void get_facing_orthogonal() {

  float threshold = 0.1;  // idk need to adjust this

  float L1 = sensor("L1");  // LISA DO THIS
  float L2 = sensor("L2");
  float R1 = sensor("R1");
  float R2 = sensor("R2");
  float L_avg = (L1 + L2) / 2;
  float R_avg = (R1 + R2) / 2;

  
  while (( (L_avg < R_avg) && (abs(L1 - L2) > threshold)) || ( (R_avg < L_avg) && (abs(R1 - R2) > threshold)) ) {

    L1 = sensor("L1");
    L2 = sensor("L2");
    R1 = sensor("R1");
    R2 = sensor("R2");
    L_avg = (L1 + L2) / 2;
    R_avg = (R1 + R2) / 2;

    if (L_avg < R_avg) {  // if L is more accurate (short distance) than R, favour the L measurements

      if (L1 > L2) {
        rotateCCW(15);
      } else if (L1 < L2) {
        rotateCW(15);
      }

    } else if (R_avg < L_avg) {

      if (R2 > R1) {
        rotateCCW(15);
      } else if (R2 < R1) {
        rotateCW(15);
      }
    }
  }
  // }
  // }
  // while (((L1 > L2) && ((abs(L1 - L2)) > threshold)) || ((R2 > R1) && ((abs(R2 - R1)) > threshold))) {
  //   rotateCW(15);
  //   L1 = sensor("L1");
  //   L2 = sensor("L2");
  //   R1 = sensor("R1");
  //   R2 = sensor("R2");
  // }
  // while (((L1 < L2) && ((abs(L1 - L2)) > threshold)) || ((R2 < R1) && ((abs(R2 - R1)) > threshold))) {
  //   rotateCCW(15);
  //   L1 = sensor("L1");
  //   L2 = sensor("L2");
  //   R1 = sensor("R1");
  //   R2 = sensor("R2");
  // }
}

char get_oposite_direction(char direction) {

  if (direction == 'F') {
    return 'B';
  }

  else if (direction == 'B') {
    return 'F';
  }

  else if (direction == 'R') {
    return 'L';
  }

  else if (direction == 'L') {
    return 'R';
  }
}

void get_centered() {

  // This funtion assumes that you have already used the get_orthogonal function and you are in a square that you want to be, but slightly off centered

  float target_centered_distance = 2.5;
  float distance_threshold = 1.0;
  float max_acceptable_sensor_reading = 17.0;  // we can change this value smaller if we find that the sensors are not as accurate at farther distances
  float step_value = 1.5;                      // make this as small as posible, need to test it

  float F = sensor("F");
  float B = sensor("B");
  float L = (sensor("L1") + sensor("L2")) / 2;
  float R = (sensor("R1") + sensor("R2")) / 2;

  struct Sensor {
    char* key;
    int value;
  };

  Sensor sensors[] = {
    { "F", F },
    { "B", B },
    { "L1", L },
    { "R1", R }

  };

  for (int i = 0; i < 4; i++) {
    // blinkLED(i);


    char* sensor_direction = sensors[i].key;
    float sensor_value = sensors[i].value;
    Serial.print(sensor_direction);
    Serial.print(": ");
    Serial.println(sensor_value);


    // int sensor_value = pair.first;
    // char sensor_direction = pair.second;

    if (sensor_value < max_acceptable_sensor_reading) {  // This ensures far distances are trashed
      
      float centered_distance = ((sensor_value / 12.0) - floor(sensor_value / 12.0)) * 12.0;

      while (abs(centered_distance - target_centered_distance) > distance_threshold) {  // While you're not centered in the block acording to that sensor
        Serial.println("entered while");
        
        if (centered_distance > target_centered_distance) {
          //MOVE IN THE DIRECTION TOWARDS THE SENSOR
          Serial.println("trying to move in direction");
          
          move(sensor_direction[0], step_value);
        } else if (centered_distance < target_centered_distance) {
          Serial.println("trying to move opposite direction)");
          //MOVE IN THE DIRECTION AWAY FROM THE SENSOR
          move(get_oposite_direction(sensor_direction[0]), step_value);
        }

        Serial.println("getting new sensor value");
        if (sensor_direction == "L1") {
          sensor_value = (sensor(sensor_direction) + sensor("L2")) / 2;
        } else if (sensor_direction == "R1") {
          sensor_value = (sensor(sensor_direction) + sensor("R2")) / 2;
        } else {
          sensor_value = sensor(sensor_direction);
        }
        centered_distance = ((sensor_value / 12.0) - floor(sensor_value / 12.0)) * 12.0;
        Serial.print("new centered_distance = ");
        Serial.println(centered_distance);
      }
    }
  }
}

int determine_block_num() {

  // asumes your in middle of a block and that your orthogonal
  //this function returns the curent block value

  // 1 -> 1 wall
  // 2 -> 2 walls that are oposite
  // 3 -> 3 walls
  // 5 -> 2 walls that are adjacent

  bool L1;
  bool R1;
  bool F;
  bool B;

  bool oposite = false;

  int block;
  int num_true = 0;

  L1 = is_wall("L1");  // LISA DO THIS
  R1 = is_wall("R1");
  F = is_wall("F");
  B = is_wall("B");


  //  determines how many sensors are true
  if (L1 == true) {
    num_true += 1;
  }

  if (R1 == true) {
    num_true += 1;
  }

  if (F == true) {
    num_true += 1;
  }

  if (B == true) {
    num_true += 1;
  }

  // determines if there's posibility of oposite
  if ((B == true && F == true) || (L1 == true && R1 == true)) {
    oposite = true;
  }


  // checks for 0 walls
  if (num_true == 0) {
    block = 4;
  }

  // checks for 1 wall
  else if (num_true == 1) {
    block = 1;
  }

  // checks for 3 walls
  else if (num_true == 3) {
    block = 3;
  }

  // checks for 2 walls that are adjacent
  else if ((num_true == 2) && (oposite == false)) {
    block = 5;
  }
  //  checks for 2 walls that are oposite
  else if ((num_true == 2) && (oposite == true)) {
    block = 2;
  }


  else {
    Serial.println("No block number found");
  }


  return block;
}

int update_posible_locations(int current_block_num, int previous_block_num, int count) {


  /* 
    uses previous and current block numbers to update possible block locations
    output is the new posible_locations array
  */


  // if its the first time that we are updating locations
  if (previous_block_num == 6) {

    // loop through all of the possile locations (using only )
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 8; ++j) {

        int posible_location = possible_locations[i][j];  // get 0 or 1
        int block_value = block_values[i][j];             // get 1,2,3,4,5 number

        if (posible_location == 1) {  // if it's a valid square

          if (current_block_num != block_value) {  // if we don't have the right block value
            possible_locations[i][j] = 0;          // get rid of the square
          }
        }
      }
    }
  }

  // if it's not the first time that we are upating locations (using both inputs)
  else if (previous_block_num != 6) {

    for (int row = 0; row < 4; row++) {
      for (int col = 0; col < 8; col++) {

        if (possible_locations[row][col] == count) {  // 1 means that you could have been there

          //possible_locations[row][col] = 1;

          // 2 indicates that we could be there now

          // if (current_block_num == previous_block_num){     // deals with the double case
          //   possible_locations[row][col] = count+1;
          // }

          if ((row - 1 > -1) && (block_values[row - 1][col] == current_block_num)) {  // check up
            possible_locations[row - 1][col] = count + 1;
          }

          if ((row + 1 < 4) && (block_values[row + 1][col] == current_block_num)) {  // check down
            possible_locations[row + 1][col] = count + 1;
          }

          if ((col - 1 > -1) && (block_values[row][col - 1] == current_block_num)) {  // check left
            possible_locations[row][col - 1] = count + 1;
          }

          if ((col + 1 < 8) && (block_values[row][col + 1] == current_block_num)) {  // check right
            possible_locations[row][col + 1] = count + 1;
          }
        }
      }
    }
  }
}

char get_movement_direction(char* previous_direction_traveled) {

  // takes in the previous direction traveled and returns the new direction that we should travel in

  // if its the first time moving
  if (previous_direction_traveled == '0') {

    char direction = get_biggest_direction();
    return direction;

  }

  // if it's not the fist time moving
  else {
    
    char direction = get_biggest_direction();

    if (direction != 'B'){
      return direction;
    }

    else{
      //return get_second_biggest_direction();            // LISA DO THIS //UNCOMMENT THIS !!!!!!!!!!!!!!!!!!! AFTER
    }
    //bool sensor_reading = 0;
  }
  //   // gets the sensor reading in the direction that we just moved
  //   if (previous_direction_traveled == "L") {
  //     sensor_reading = is_wall("L1");
  //   } else if (previous_direction_traveled == "R") {
  //     sensor_reading = is_wall("R1");
  //   } else {
  //     sensor_reading = is_wall(previous_direction_traveled);
  //   }

  //   // idealy continue moving in the same direction if we can
  //   if (sensor_reading == false) {
  //     return previous_direction_traveled;
  //   }

  //   // check the left and right directions relative to the previous direction traveled
  //   if (previous_direction_traveled == "F") {

  //     if (is_wall("L") == false) {
  //       return ("L");
  //     } else if (is_wall("R") == false) {
  //       return ("R");
  //     }
  //   }

  //   else if (previous_direction_traveled == "L") {

  //     if (is_wall("B") == false) {
  //       return ("B");
  //     } else if (is_wall("F") == false) {
  //       return ("F");
  //     }

  //   }

  //   else if (previous_direction_traveled == "R") {
  //     if (is_wall("F") == false) {
  //       return ("F");
  //     } else if (is_wall("B") == false) {
  //       return ("B");
  //     }
  //   }

  //   else {
  //     if (is_wall("R") == false) {
  //       return ("R");
  //     } else if (is_wall("L") == false) {
  //       return ("L");
  //     }
  //   }
}


// IDK Why this is here but its important dont delete
struct Position {
  int row;
  int col;
};

bool is_localized(int count) {

  // returns true if localized, if not its false

  int possible_spots = 0;

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 8; ++j) {

      if (possible_locations[i][j] == count) {
        possible_spots += 1;
      }
    }
  }

  if (possible_spots == 1) {
    return true;
  } else {
    return false;
  }
}

Position get_localized_position(int count) {

  // returns localized coordinates, assumes that you localized

  int possible_spots = 0;

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 8; ++j) {

      if (possible_locations[i][j] == count) {
        return { i, j };
      }
    }
  }

  // use with 
  // Position pos = get_localized_position(count);
  // Serial.println(pos.row);
  // Serial.println(pos.col);
}

void get_localized_position2(int count, int &row, int &col) {

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 8; j++) {
      if (possible_locations[i][j] == count) {
        row = i;
        col = j;
      }
    }
  }
}

// int get_row(int count){
//   for (int i = 0; i < 4; i++) {
//     for (int j = 0; j < 8; j++) {
//       if (possible_locations[i][j] == count) {
//         return row;
//       }
//     }
//   }
// }

// int get_col(int count){
//   for (int i = 0; i < 4; i++) {
//     for (int j = 0; j < 8; j++) {
//       if (possible_locations[i][j] == count) {
//         return col;
//       }
//     }
//   }
// }


void face_north(int count, char curr_dir) {
  // once localized, rotate in place until the robot is facing north

  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 8; col++) {

      if (possible_locations[row][col] == count) {  // find the localized position

        if ((row == 1) && (col == 5)) {  // edge case with no walls on any side
          // get all sensor readings and face the smallest direction

          if (sensor("B") < 24.0) {
            rotateCW(180);
          } else if (sensor("L1") < 24.0) {
            rotateCCW(90);
          } else if (sensor("R1") < 24.0) {
            rotateCW(90);
          }

        } else {

          if ((row - 1 > -1) && (possible_locations[row - 1][col] == (count - 1))) {  // check up
            // if robot came from up
            if (curr_dir == 'B') {
              // do nothing, already facing north
            } else if (curr_dir == 'F') {
              rotateCW(180);
            } else if (curr_dir == 'L') {
              rotateCW(90);
            } else if (curr_dir == 'R') {
              rotateCCW(90);
            }
          }

          if ((row + 1 < 4) && (block_values[row + 1][col] == (count - 1))) {  // check down
            // if robot came from down
            if (curr_dir == 'F') {
              // do nothing, already facing north
            } else if (curr_dir == 'B') {
              rotateCW(180);
            } else if (curr_dir == 'L') {
              rotateCCW(90);
            } else if (curr_dir == 'R') {
              rotateCW(90);
            }
          }

          if ((col - 1 > -1) && (block_values[row][col - 1] == (count - 1))) {  // check left
            // if robot came from left
            if (curr_dir == 'R') {
              // do nothing, already facing north
            } else if (curr_dir == 'L') {
              rotateCW(180);
            } else if (curr_dir == 'F') {
              rotateCCW(90);
            } else if (curr_dir == 'B') {
              rotateCW(90);
            }
          }

          if ((col + 1 < 8) && (block_values[row][col + 1] == (count - 1))) {  // check right
            // if robot came from right
            if (curr_dir == 'L') {
              // do nothing, already facing north
            } else if (curr_dir == 'R') {
              rotateCW(180);
            } else if (curr_dir == 'B') {
              rotateCCW(90);
            } else if (curr_dir == 'F') {
              rotateCW(90);
            }
          }
        }
      }
    }
  }
}