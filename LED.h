const int LEDpin = 53;

void blinkLED(int num) {
  for (int i = 0; i < num; i++) {
    digitalWrite(LEDpin, HIGH);
    delay(200);  // LED on for 0.5 sec
    digitalWrite(LEDpin, LOW);
    delay(200);  // LED off for 0.5 sec
  }
}

void blinkLED_location(int count){
  int row, col;
  get_localized_position2(count, row, col);
  blinkLED(row+1);
  delay(1000);
  blinkLED(col+1);
}
