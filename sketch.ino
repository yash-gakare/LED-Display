#include <LedControl.h>

// pins
int dinPin = 12;
int clkPin = 11;
int csPin = 10;
int buttonPin = 2;
int potPin = A0;

// LedControl(DIN, CLK, CS, number of matrices)
LedControl lc = LedControl(dinPin, clkPin, csPin, 1);

// each number is one row of the 8x8 grid (1 = LED on)
byte letterH[8] = {B01000010, B01000010, B01000010, B01111110, B01000010, B01000010, B01000010, B00000000};
byte letterE[8] = {B01111110, B01000000, B01000000, B01111100, B01000000, B01000000, B01111110, B00000000};
byte letterL[8] = {B01000000, B01000000, B01000000, B01000000, B01000000, B01000000, B01111110, B00000000};
byte letterO[8] = {B00111100, B01000010, B01000010, B01000010, B01000010, B01000010, B00111100, B00000000};
byte heart[8]   = {B01100110, B11111111, B11111111, B11111111, B01111110, B00111100, B00011000, B00000000};
byte smiley[8]  = {B00111100, B01000010, B10100101, B10000001, B10100101, B10011001, B01000010, B00111100};

int mode = 0;            // which mode we are in
int lastButton = HIGH;   // remember the old button state
int letterNumber = 0;    // which letter of HELLO we are showing

// flip a row left-to-right (fixes the mirrored picture)
byte flipRow(byte b) {
  byte result = 0;
  for (int i = 0; i < 8; i++) {
    if (b & (1 << i)) {
      result = result | (1 << (7 - i));
    }
  }
  return result;
}

// draw 8 rows on the matrix
void draw(byte picture[8]) {
  for (int row = 0; row < 8; row++) {
    lc.setRow(0, row, flipRow(picture[row]));
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(buttonPin, INPUT_PULLUP);   // button connects pin to GND when pressed

  lc.shutdown(0, false);   // wake up the matrix
  lc.setIntensity(0, 8);   // brightness (0 to 15)
  lc.clearDisplay(0);

  // small test: turn ALL LEDs on for 1 second
  for (int row = 0; row < 8; row++) {
    lc.setRow(0, row, B11111111);
  }
  Serial.println("Test: all LEDs on");
  delay(1000);
  lc.clearDisplay(0);

  Serial.println("Ready! Press the button to change mode.");
}

void loop() {
  // check the button
  int button = digitalRead(buttonPin);
  if (button == LOW && lastButton == HIGH) {   // just pressed
    mode = mode + 1;
    if (mode > 3) {
      mode = 0;
    }
    Serial.print("Mode: ");
    Serial.println(mode);
    lc.clearDisplay(0);
    delay(200);   // wait a bit so one press is not counted twice
  }
  lastButton = button;

  // show something depending on the mode
  if (mode == 0) {
    // show H E L L O one by one
    if (letterNumber == 0) draw(letterH);
    if (letterNumber == 1) draw(letterE);
    if (letterNumber == 2) draw(letterL);
    if (letterNumber == 3) draw(letterL);
    if (letterNumber == 4) draw(letterO);
    letterNumber = letterNumber + 1;
    if (letterNumber > 4) {
      letterNumber = 0;
    }
    delay(600);
  }
  else if (mode == 1) {
    draw(heart);
  }
  else if (mode == 2) {
    draw(smiley);
  }
  else if (mode == 3) {
    // read the pot (0 to 1023) and turn it into 0 to 8 columns
    int value = analogRead(potPin);
    int columns = map(value, 0, 1023, 0, 8);

    for (int col = 0; col < 8; col++) {
      for (int row = 0; row < 8; row++) {
        if (col < columns) {
          lc.setLed(0, row, 7 - col, true);
        } else {
          lc.setLed(0, row, 7 - col, false);
        }
      }
    }
    Serial.print("Pot value: ");
    Serial.print(value);
    Serial.print("  columns lit: ");
    Serial.println(columns);
    delay(200);
  }
}