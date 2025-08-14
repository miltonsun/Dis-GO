#include <FastLED.h>
#include <main.h>

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, WIDTH * HEIGHT);
  FastLED.setBrightness(LED_BRIGHTNESS);
  fillVirtualCanvasChunks();
  //loadWindowFromVirtualCanvas();
  pinMode(pinSW, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pinSW), syncISR, FALLING);
}

void loop() {
  //Moves frame
  EVERY_N_MILLISECONDS(20) {
    readJoystickAndUpdateOffset();
  }
  // Display on 8x8 LED panel
  if (hold == false) {
    loadWindowFromVirtualCanvas();
  }
  else {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
      leds[i] = CRGB::Black;
    }
    FastLED.show();
  }
  
  EVERY_N_MILLISECONDS(50) {
    handleSerialTask();
  }
  
  if(ISRstate == true) {
    checkButtonPressed();
    ISRstate = false;
    delay(50);
  }
  if (state == "double") {
    autoMove();
  }
}

// Checking if the button is pressed or held
void checkButtonPressed() {
  state = "unknown";
  boolean buttonReleased = false;
  unsigned long currentTime = millis();  // current time
  Serial.println("im checking");
  
  delay(50);
  while (millis() - currentTime < 500) {
    
    if (digitalRead(pinSW) == HIGH) {
      delay(50);
      buttonReleased = true;
      state = "single";
    }
    if (buttonReleased == true) {
      if (digitalRead(pinSW) == LOW) {
        state = "double";
        delay(50);
        break;
      }
    }
  }

  if (state == "single") {
    Serial.println("single");
    n = (n + 1) % 3;
    fillVirtualCanvasChunks();
  }
  else if (state == "double") {
    Serial.println("double");
    // 'Double' action done in loop
  }
  else {
    while (millis() - currentTime < 3000) {
      if (digitalRead(pinSW) == HIGH) {
        buttonReleased = true;
        delay(50);
        // 'Single' action
        n = (n + 1) % 3;
        Serial.println("single");
        fillVirtualCanvasChunks();
        break;
      
    }
  }
  if (buttonReleased == false) {
    Serial.println("hold");
    // 'Hold' action
    hold = !hold;
  }
}}

// Automatically showcasing the colors on the LED panel
void autoMove() {
  unsigned long now = millis();

  // Move every 100 ms
  if (now - lastAutoMoveTime > 20) {
    lastAutoMoveTime = now;

    switch (autoState) {
      case 0: // move right
        if (xOffset < 16) {
          xOffset++;
        } else {
          autoState = 1;
        }
        break;

      case 1: // move down
        if (yOffset < 16) {
          yOffset++;
        } else {
          autoState = 2;
        }
        break;

      case 2: // move left
        if (xOffset > 0) {
          xOffset--;
        } else {
          autoState = 3;
        }
        break;

      case 3: // move up
        if (yOffset > 0) {
          yOffset--;
        } else {
          autoState = 0;
        }
        break;
    }
  }
}

// Returns LED index for serpentine layout
int pt(int x, int y) {
  if (y % 2 == 0) {
    return y * WIDTH + x;
  } else {
    return y * HEIGHT + (WIDTH - 1 - x);
  }
}

// Fill the 24x24 canvas with 9 color chunks
void fillVirtualCanvasChunks() {
  Serial.println(n);
  CRGB colors[9];  // declare once, visible to the whole function

  if (n == 0) {
    CRGB temp[9] = {
      CRGB::Red, CRGB::Blue, CRGB::Red,
      CRGB::Blue, CRGB::Red, CRGB::Blue,
      CRGB::Red, CRGB::Blue, CRGB::Red
    };
    memcpy(colors, temp, sizeof(colors));
  }
  else if (n == 1) {
    CRGB temp[9] = {
      CRGB::Blue, CRGB::Gray, CRGB::White,
      CRGB::Blue, CRGB::Teal, CRGB::Navy,
      CRGB::Orange, CRGB::Purple, CRGB::Yellow
    };
    memcpy(colors, temp, sizeof(colors));
  }
  else if (n == 2) {
    patterns(colors);
    return;
  }

  for (int chunkY = 0; chunkY < 3; chunkY++) {
    for (int chunkX = 0; chunkX < 3; chunkX++) {
      CRGB color = colors[chunkY * 3 + chunkX];
      for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
          virtualCanvas[chunkY * 8 + x][chunkX * 8 + (7 - y)] = color;

        }
      }
    }
  }
}

// Different patterns used
void patterns(CRGB colors[9]) {
  // 1 = lit pixel, 0 = black
  uint8_t pattern1[8][8] = {
    {0,0,0,0,0,0,0,0},
    {0,1,0,0,0,0,1,0},
    {0,1,0,0,0,0,1,0},
    {0,1,1,1,1,1,1,0},
    {0,1,0,0,0,0,1,0},
    {0,1,0,0,0,0,1,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}
  };
  uint8_t pattern2[8][8] = {
    {0,0,0,0,0,0,0,0},
    {0,0,0,1,0,0,0,0},
    {0,0,1,1,1,0,0,0},
    {0,0,1,1,1,1,0,0},
    {0,0,0,1,1,1,1,0},
    {0,0,1,1,1,1,0,0},
    {0,0,1,1,1,0,0,0},
    {0,0,0,1,0,0,0,0}
  };
  uint8_t pattern3[8][8] = {
    {0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,1,0},
    {0,0,0,0,0,0,1,0},
    {0,0,0,0,0,0,1,0},
    {0,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}
  };

  // assign a color for each chunk
  CRGB temp[9] = {
    CRGB::Cyan, CRGB::Blue, CRGB::Green,
    CRGB::Red, CRGB::Purple, CRGB::Orange,
    CRGB::Cyan, CRGB::Pink, CRGB::White
  };
  memcpy(colors, temp, sizeof(temp));

  // all patterns in an array for easier looping
  uint8_t (*patterns[9])[8] = {
    pattern1, pattern2, pattern3,
    pattern2, pattern1, pattern2,
    pattern3, pattern2, pattern1
  };

  // Fill the 24x24 virtual canvas
  for (int chunkY = 0; chunkY < 3; chunkY++) {
    for (int chunkX = 0; chunkX < 3; chunkX++) {
      int idx = chunkY * 3 + chunkX;
      CRGB c = colors[idx];
      for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
          if (patterns[idx][y][x] == 1)
            virtualCanvas[chunkY * 8 + y][chunkX * 8 + x] = c;
          else
            virtualCanvas[chunkY * 8 + y][chunkX * 8 + x] = CRGB::Black;
        }
      }
    }
  }
}

// Copy 8x8 portion from virtual canvas to the LED panel
void loadWindowFromVirtualCanvas() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int virtualX = x + xOffset;
      int virtualY = y + yOffset;

      // Bounds check just in case
      if (virtualX >= 0 && virtualX < VIRTUAL_WIDTH && virtualY >= 0 && virtualY < VIRTUAL_HEIGHT) {
        leds[pt(x, y)] = virtualCanvas[virtualY][virtualX];
      }
    }
  }
  FastLED.show();
}

void interpretCommand(String command) {
  command.trim();
  
  // Find the first space to separate command from arguments
  int spaceIndex = command.indexOf(' ');
  
  // Extract command and arguments
  String cmd = command.substring(0, spaceIndex);
  String args = command.substring(spaceIndex + 1);
  
  Serial.println("Command: " + cmd);
  Serial.print("Arguments: " + args);

  // Parse arguments into string array
  const int maxArgs = 10;  // Maximum number of arguments
  String argArray[maxArgs];
  int argCount = 0;
  int lastIndex = 0;
  for (int i = 0; i <= args.length(); i++) {
    if (i == args.length() || args.charAt(i) == ',') {
      if (i > lastIndex && argCount < maxArgs) {
        argArray[argCount] = args.substring(lastIndex, i);
        argArray[argCount].trim();
        argCount++;
      }
      lastIndex = i + 1;
    }
  }

  //Identify the command and execute on it
  cmd.trim();
  if (cmd == "on") {
    leds[argArray[0].toInt()]=CRGB::Blue;
    FastLED.show();
  }
  if (cmd == "off") {
    leds[argArray[0].toInt()]=CRGB::Black;
    FastLED.show();
  }
}

void handleSerialTask() {
  // Read available characters
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    inputString += inChar;
    
    // Check if command is complete
    if (inChar == '\n') {
      stringComplete = true;
    }
  }

  // Process complete command
  if (stringComplete) {
    interpretCommand(inputString);
    
    // Clear for next command
    inputString = "";
    stringComplete = false;
  }
}

// Move the window based on joystick input
void readJoystickAndUpdateOffset() {
  joyX = analogRead(JOY_X);
  joyY = analogRead(JOY_Y);

  calibratedJoyX = joyX - 4095/2 + 116;
  calibratedJoyY = joyY - 4095/2 + 83;

  //down
  if (calibratedJoyX >= 50 && xOffset < 16) {
    ax = calibratedJoyX + ax;
    if (ax > 2000) {
      xOffset++;
      ax -= 2000;
    }
  }
  //up
  else if (calibratedJoyX <= -50 && xOffset > 0) {
    ax = calibratedJoyX + ax;
    if (ax < -2000) {
      xOffset--;
      ax += 2000;
    }
  }
  //right
  if (calibratedJoyY >= 50 && yOffset > 0) {
    ay = calibratedJoyY + ay;
    if (ay > 2000) {
      yOffset--;
      ay -= 2000;
    }
  }
  //left
  else if (calibratedJoyY <= -50 && yOffset < 16) {
    ay = calibratedJoyY + ay;
    if (ay < -2000) {
      yOffset++;
      ay += 2000;
    }
  }
}

// Interrupt service routine for when the button is pressed
void syncISR(void) {
  //Serial.print("test");
  ISRstate = true;
}