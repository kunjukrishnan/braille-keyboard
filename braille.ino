/* 
 * Braille Keyboard with Backspace and Caps Lock
 * - Toggles between uppercase and lowercase
 * - Clean and organized structure
 */

// Pin Definitions
const byte dotPins[6] = {2, 3, 4, 5, 6, 7};  // Braille dots 1-6
const byte enterPin = 8;                      // Enter key
const byte backspacePin = 9;                  // Backspace key
const byte capsPin = 10;                      // Caps Lock key
const unsigned long debounceDelay = 50;       // Debounce time in ms

// State Tracking
bool storedDots[6] = {false};                 // Track pressed dots
bool capsLock = false;                        // Caps Lock state
bool lastDotStates[6] = {HIGH};               // Last state of dots
bool lastEnterState = HIGH;                   // Last state of Enter
bool lastBackspaceState = HIGH;               // Last state of Backspace
bool lastCapsState = HIGH;                    // Last state of Caps

void setup() {
  Serial.begin(9600);
  
  // Initialize all pins with pull-ups
  for (byte i = 0; i < 6; i++) {
    pinMode(dotPins[i], INPUT_PULLUP);
  }
  pinMode(enterPin, INPUT_PULLUP);
  pinMode(backspacePin, INPUT_PULLUP);
  pinMode(capsPin, INPUT_PULLUP);
  
  Serial.println("READY");  // Ready signal for Python
}

void loop() {
  checkDotPresses();
  checkEnterPress();
  checkBackspacePress();
  checkCapsPress();
}

void checkDotPresses() {
  for (byte i = 0; i < 6; i++) {
    bool currentState = digitalRead(dotPins[i]);
    
    if (currentState != lastDotStates[i]) {
      delay(debounceDelay);
      currentState = digitalRead(dotPins[i]);
      
      if (currentState == LOW && lastDotStates[i] == HIGH) {
        storedDots[i] = true;
        Serial.print("DOT:");
        Serial.println(i+1);
      }
      lastDotStates[i] = currentState;
    }
  }
}

void checkEnterPress() {
  bool enterPressed = (digitalRead(enterPin) == LOW);
  
  if (enterPressed && !lastEnterState) {
    delay(debounceDelay);
    if (digitalRead(enterPin) == LOW) {
      char letter = getBrailleLetter(storedDots);
      
      // Apply Caps Lock
      if (!capsLock && letter >= 'A' && letter <= 'Z') {
        letter = letter + 32;  // Convert to lowercase
      }
      
      Serial.print("LETTER:");
      Serial.println(letter);
      memset(storedDots, 0, sizeof(storedDots));
    }
  }
  lastEnterState = enterPressed;
}

void checkBackspacePress() {
  bool backspacePressed = (digitalRead(backspacePin) == LOW);
  
  if (backspacePressed && !lastBackspaceState) {
    delay(debounceDelay*2);
    if (digitalRead(backspacePin) == LOW) {
      Serial.println("BACKSPACE");
      memset(storedDots, 0, sizeof(storedDots));
    }
  }
  lastBackspaceState = backspacePressed;
}

void checkCapsPress() {
  bool capsPressed = (digitalRead(capsPin) == LOW);
  
  if (capsPressed && !lastCapsState) {
    delay(debounceDelay);
    if (digitalRead(capsPin) == LOW) {
      capsLock = !capsLock;  // Toggle Caps Lock state
      Serial.print("CAPS:");
      Serial.println(capsLock ? "ON" : "OFF");
    }
  }
  lastCapsState = capsPressed;
}

char getBrailleLetter(const bool dots[6]) {
  const char* brailleMap[26] = {
    "100000", "110000", "100100", "100110", "100010",
    "110100", "110110", "110010", "010100", "010110",
    "101000", "111000", "101100", "101110", "101010",
    "111100", "111110", "111010", "011100", "011110",
    "101001", "111001", "010111", "101101", "101111",
    "101011"
  };

  char pattern[7];
  for (byte i = 0; i < 6; i++) {
    pattern[i] = dots[i] ? '1' : '0';
  }
  pattern[6] = '\0';

  for (byte i = 0; i < 26; i++) {
    if (strcmp(pattern, brailleMap[i]) == 0) {
      return 'A' + i;
    }
  }
  return '?';
}
