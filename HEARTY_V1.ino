#define clk 1   // SRCLK
#define rclk 2  // RCLK  
#define data 0  // SER
#define butt 3  // Button (active low with external pullup)

int tm = 50;        // Timing variable (adjustable)
int currentMode = 0; // Current mode (0-5)

// Timing variables for non-blocking operation
unsigned long lastUpdate = 0;
unsigned long modeStartTime = 0;
int animationStep = 0;
bool animationDirection = true;
unsigned char currentPattern = 0;

// Button handling
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  pinMode(clk, OUTPUT);
  pinMode(rclk, OUTPUT);
  pinMode(data, OUTPUT);
  pinMode(butt, INPUT);  // External pullup, active low
  
  digitalWrite(data, LOW);
  digitalWrite(clk, LOW);
  digitalWrite(rclk, LOW);
  
  // Clear all LEDs
  display(0b00000000);
  delay(500);
  
  modeStartTime = millis();
}

void loop() {
  // Non-blocking button check
  checkButton();
  
  // Execute current mode (non-blocking)
  switch(currentMode) {
    case 0:
      tm = 50;
      stringDisplay();
      break;
    case 1:
      tm = 20;
      bouncingChaser();
      break;
    case 2:
      tm = 30;
      fillAndEmpty();
      break;
    case 3:
      tm = 45;
      alternatingPattern();
      break;
    case 4:
      tm = 40;
      backAndForth();
      break;
    case 5:
      tm = 10;
      randomTwinkle();
      break;
  }
}

// Non-blocking button check with debouncing
void checkButton() {
  bool buttonState = digitalRead(butt);
  
  // Check for button press (HIGH to LOW transition for active low)
  if(buttonState == LOW && lastButtonState == HIGH && (millis() - lastDebounceTime) > debounceDelay) {
    // Button pressed!
    currentMode = (currentMode + 1) % 6;
    modeStartTime = millis();
    animationStep = 0;
    animationDirection = true;
    currentPattern = 0;
    lastDebounceTime = millis();
  }
  
  lastButtonState = buttonState;
}

// Your original display function
void display(unsigned char c) {
  for(int i = 7; i >= 0; i--) {
    bool bit = (c >> i) & 1;
    digitalWrite(data, bit);
    digitalWrite(clk, HIGH);
    digitalWrite(clk, LOW);
  }
  digitalWrite(rclk, HIGH);
  digitalWrite(rclk, LOW);
}

// Mode 0: Display string patterns
void stringDisplay() {
  unsigned char myString[] = {
    'T','E','\0','I','\0'
  };
  
  int arrayLength = sizeof(myString) / sizeof(myString[0]);
  
  if(millis() - lastUpdate >= (tm * 20)) {
    display(myString[animationStep]);
    animationStep = (animationStep + 1) % arrayLength;
    lastUpdate = millis();
  }
}

// Mode 1: Bouncing chaser
void bouncingChaser() {
  if(millis() - lastUpdate >= (tm * 4)) {
    if(animationDirection) {
      // Moving right
      display(1 << animationStep);
      animationStep++;
      if(animationStep >= 8) {
        animationStep = 6;
        animationDirection = false;
      }
    } else {
      // Moving left
      display(1 << animationStep);
      animationStep--;
      if(animationStep < 0) {
        animationStep = 1;
        animationDirection = true;
      }
    }
    lastUpdate = millis();
  }
}

// Mode 2: Fill and empty
void fillAndEmpty() {
  static bool isPaused = false;
  static unsigned long pauseStart = 0;
  
  if(isPaused) {
    // During pause, check if pause time is over
    if(millis() - pauseStart >= (tm * 15)) {
      isPaused = false;
      lastUpdate = millis();
    }
    return;
  }
  
  if(millis() - lastUpdate >= (tm * 6)) {
    if(animationDirection) {
      // Filling
      currentPattern |= (1 << (7 - animationStep));
      display(currentPattern);
      animationStep++;
      if(animationStep >= 8) {
        // Start pause after filling complete
        isPaused = true;
        pauseStart = millis();
        animationStep = 0;
        animationDirection = false;
        return;
      }
    } else {
      // Emptying
      currentPattern &= ~(1 << (7 - animationStep));
      display(currentPattern);
      animationStep++;
      if(animationStep >= 8) {
        // Start pause after emptying complete
        isPaused = true;
        pauseStart = millis();
        animationStep = 0;
        animationDirection = true;
        currentPattern = 0;
        return;
      }
    }
    lastUpdate = millis();
  }
}

// Mode 3: Fast alternating pattern
void alternatingPattern() {
  if(millis() - lastUpdate >= (tm * 2)) {
    if(animationDirection) {
      display(0b10101010);
    } else {
      display(0b01010101);
    }
    animationDirection = !animationDirection;
    lastUpdate = millis();
  }
}

// Mode 4: Back and forth
void backAndForth() {
  static int positions[] = {7, 0, 6, 1, 5, 2, 4, 3};
  static bool isPaused = false;
  static unsigned long pauseStart = 0;
  
  if(isPaused) {
    // During pause, check if pause time is over
    if(millis() - pauseStart >= (tm * 20)) {
      isPaused = false;
      lastUpdate = millis();
    }
    return;
  }
  
  if(millis() - lastUpdate >= (tm * 8)) {
    if(animationDirection) {
      // Filling
      currentPattern |= (1 << positions[animationStep]);
      display(currentPattern);
      animationStep++;
      if(animationStep >= 8) {
        // Start pause after filling complete
        isPaused = true;
        pauseStart = millis();
        animationStep = 0;
        animationDirection = false;
        return;
      }
    } else {
      // Emptying
      currentPattern &= ~(1 << positions[animationStep]);
      display(currentPattern);
      animationStep++;
      if(animationStep >= 8) {
        // Start pause after emptying complete
        isPaused = true;
        pauseStart = millis();
        animationStep = 0;
        animationDirection = true;
        currentPattern = 0;
        return;
      }
    }
    lastUpdate = millis();
  }
}

// Mode 5: Random twinkling
void randomTwinkle() {
  if(millis() - lastUpdate >= (tm * 3)) {
    // Randomly flip some LED states
    for(int i = 0; i < 8; i++) {
      if((millis() + i) % 37 < 11) {  // Pseudo-random without random()
        currentPattern ^= (1 << i);
      }
    }
    display(currentPattern);
    lastUpdate = millis();
  }
}