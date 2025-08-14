#include <FastLED.h>
// LED brightness (used in setup)
#define LED_BRIGHTNESS 100

// LED panel
#define WIDTH 8
#define HEIGHT 8
#define DATA_PIN D10
CRGB leds[WIDTH * HEIGHT];

// Virtual canvas size
#define VIRTUAL_WIDTH 24
#define VIRTUAL_HEIGHT 24
CRGB virtualCanvas[VIRTUAL_HEIGHT][VIRTUAL_WIDTH];

// Joy  stick analog pins
#define JOY_X A9
#define JOY_Y A8

// Joystick button digital pin
constexpr uint8_t pinSW = D7; 

// Frame offsets
int xOffset = 0;
int yOffset = 0;

// Variable to change themes
int n = 0;

// Number of colors in each theme
CRGB colors[9];

// Current reading of joystick values
int joyX;
int joyY;

// X and Y joystick values after changing the center value to ~0 from ~2000
int calibratedJoyX;
int calibratedJoyY;

// Placeholder variables to hold the values to control how fast the LEDs move
int ax;
int ay;

// Global variables for serial handling
String inputString = "";
boolean stringComplete = false;

// Checks if the button is pressed and ISR is running
boolean ISRstate = false;

String state = "unknown";

// Hold state
boolean hold = false;

bool autoMoveEnabled = false;
unsigned long lastAutoMoveTime = 0;
int autoState = 0;

void fillVirtualCanvasChunks();

void loadWindowFromVirtualCanvas();

void interpretCommand(String command);

void handleSerialTask();

void readJoystickAndUpdateOffset();

void checkButtonPressed();

void syncISR(void);

void autoMove();

void patterns(CRGB colors[9]);