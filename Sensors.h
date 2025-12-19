#include <Wire.h>
#include <Adafruit_VL53L0X.h>

// ------------ SENSOR DEFINITIONS (7 sensors) ----------------

const uint8_t SENSOR_COUNT = 7;

// Shutdown pins
const uint8_t sht_pin[SENSOR_COUNT] = { A1, A2, A3, A4, A5, A6, A7 };

// New I2C addresses for each sensor
const uint8_t sensor_address[SENSOR_COUNT] = {
  0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36
};

// Array of sensor objects
Adafruit_VL53L0X lox[SENSOR_COUNT];

// Array of measurement structs
VL53L0X_RangingMeasurementData_t measure[SENSOR_COUNT];


// ---- ENUM FOR STANDARDIZED SENSOR INDEXING ----
// Instead of messy strings like "L1", "R2", etc.

enum SensorID : uint8_t {
  F = 0,    // Front
  R1 = 1,   // Right inner
  R2 = 2,   // Right outer
  B = 3,    // Back
  L2 = 4,   // Left outer
  L1 = 5,   // Left inner
  GRIP = 6  // Gripper sensor
};


// ------------------------------------------------
//                INITIALIZATION
// ------------------------------------------------
void setID() {

  // Put all sensors in reset
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    pinMode(sht_pin[i], OUTPUT);
    digitalWrite(sht_pin[i], LOW);
  }
  delay(10);

  // Bring sensors up one at a time
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    digitalWrite(sht_pin[i], HIGH);
    delay(10);

    if (!lox[i].begin(sensor_address[i])) {
      Serial.print(F("VL53L0X init fail for sensor "));
      Serial.println(i);
    }
  }

  Serial.println(F("VL53 sensors initialized"));
}


// ------------------------------------------------
//                UNIFIED SENSOR READING
// ------------------------------------------------
float readSensorMM(uint8_t index) {
  if (index >= SENSOR_COUNT) return -1;

  lox[index].rangingTest(&measure[index], false);

  if (measure[index].RangeStatus != 4)
    return measure[index].RangeMilliMeter;

  return -1;  // Out of range
}

float readSensorIN(uint8_t index) {
  float mm = readSensorMM(index);
  if (mm < 0) return -1;
  return mm / 25.4;
}


// ------------------------------------------------
//        OPTIONAL: COMPATIBILITY FUNCTIONS
// ------------------------------------------------

// Your old code uses strings like "L1", "F", "B", etc.
// This function converts them to indices.

uint8_t dirToIndex(const char* d) {
  if (!strcmp(d, "F")) return F;
  if (!strcmp(d, "R1")) return R1;
  if (!strcmp(d, "R2")) return R2;
  if (!strcmp(d, "B")) return B;
  if (!strcmp(d, "L2")) return L2;
  if (!strcmp(d, "L1")) return L1;
  if (!strcmp(d, "gripper")) return GRIP;
  return 255;  // invalid
}

float sensor(const char* direction) {
  uint8_t idx = dirToIndex(direction);
  if (idx == 255) return -1;
  return readSensorIN(idx);
}


// ------------------------------------------------
//                WALL CHECK
// ------------------------------------------------
bool is_wall(const char* direction) {
  float d = sensor(direction);
  return (d > 0 && d <= 8.0);  // threshold
}


// ------------------------------------------------
//             BIGGEST OPENING DIRECTION
// ------------------------------------------------
char get_biggest_direction() {
  // Average left & right pairs
  float f = readSensorIN(F);
  float b = readSensorIN(B);
  float r = (readSensorIN(R1) + readSensorIN(R2)) * 0.5;
  float l = (readSensorIN(L1) + readSensorIN(L2)) * 0.5;

  float best = f;
  char direction = 'F';

  if (b > best) {
    best = b;
    direction = 'B';
  }
  if (r > best) {
    best = r;
    direction = 'R';
  }
  if (l > best) {
    best = l;
    direction = 'L';
  }

  return direction;
}
