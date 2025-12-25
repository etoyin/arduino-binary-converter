// --- PINS ---
// Display Pins (Connected to Arduino D2-D8)
const int displayPins[7] = {2, 3, 4, 5, 6, 7, 8}; 

// Shift Register Pins (For Binary Output)
const int dataPin = 11;
const int latchPin = 12;
const int clockPin = 13;

// Button Pins
const int btnUp = A0;   // Count UP
const int btnDown = A1; // Count DOWN

// --- YOUR DISPLAY DATA ---
const int segmentMap[4][7][2] = {
  // Digit 1
  {{1, 2}, {1, 3}, {4, 1}, {5, 1}, {1, 4}, {2, 1}, {3, 1}},
  // Digit 2
  {{2, 3}, {2, 4}, {5, 2}, {2, 6}, {2, 5}, {3, 2}, {4, 2}},
  // Digit 3
  {{5, 4}, {3, 5}, {4, 5}, {6, 1}, {6, 3}, {4, 3}, {5, 3}},
  // Digit 4
  {{7, 6}, {6, 7}, {5, 6}, {6, 4}, {4, 6}, {6, 5}, {5, 7}}
};

// Standard 0-9 patterns
const byte numberPatterns[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

// Variables
int numberToDisplay = 0;
// Button State Tracking
int lastUpState = HIGH;
int lastDownState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50; // 50ms delay to ensure clean press

void setup() {
  // Setup Display Pins to INPUT
  for (int i = 0; i < 7; i++) {
    pinMode(displayPins[i], INPUT);
  }

  // Setup Shift Register Pins
  pinMode(dataPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  
  // Setup Button Pins with Internal Pullups
  pinMode(btnUp, INPUT_PULLUP);
  pinMode(btnDown, INPUT_PULLUP);
  
  // Initial Display
  updateBinaryLeds(numberToDisplay);
  Serial.begin(9600);
}

void loop() {
  readButtons();
  drawNumber(numberToDisplay); // This must run constantly!
}

void readButtons() {
  int readingUp = digitalRead(btnUp);
  int readingDown = digitalRead(btnDown);

  // Check UP Button (Active LOW)
  if (readingUp == LOW && lastUpState == HIGH) {
    // Button was just pressed
    delay(10); // Simple debounce
    if(digitalRead(btnUp) == LOW) {
      numberToDisplay++;
      if (numberToDisplay > 255) numberToDisplay = 0; // Wrap around
      updateBinaryLeds(numberToDisplay);
    }
  }

  // Check DOWN Button (Active LOW)
  if (readingDown == LOW && lastDownState == HIGH) {
    // Button was just pressed
    delay(10); // Simple debounce
    if(digitalRead(btnDown) == LOW) {
      numberToDisplay--;
      if (numberToDisplay < 0) numberToDisplay = 255; // Wrap around
      updateBinaryLeds(numberToDisplay);
    }
  }

  lastUpState = readingUp;
  lastDownState = readingDown;
}

// --- HELPER FUNCTIONS ---

void updateBinaryLeds(int num) {
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, num);
  digitalWrite(latchPin, HIGH);
}

void drawNumber(int num) {
  int d4 = num % 10;
  int d3 = (num / 10) % 10;
  int d2 = (num / 100) % 10;
  
  // Refresh display
  displayDigit(3, d4); 
  if (num > 9) displayDigit(2, d3);
  if (num > 99) displayDigit(1, d2);
}

void displayDigit(int digitIndex, int value) {
  for (int seg = 0; seg < 7; seg++) {
    if (numberPatterns[value][seg] == 1) {
      lightSegment(digitIndex, seg);
      delayMicroseconds(500); 
      clearDisplay(); 
    }
  }
}

void lightSegment(int digit, int segment) {
  int pinHighIndex = segmentMap[digit][segment][0] - 1;
  int pinLowIndex = segmentMap[digit][segment][1] - 1;
  
  pinMode(displayPins[pinHighIndex], OUTPUT);
  pinMode(displayPins[pinLowIndex], OUTPUT);

  digitalWrite(displayPins[pinHighIndex], HIGH);
  digitalWrite(displayPins[pinLowIndex], LOW);
}

void clearDisplay() {
  for (int i = 0; i < 7; i++) {
    pinMode(displayPins[i], INPUT);
    digitalWrite(displayPins[i], LOW);
  }
}