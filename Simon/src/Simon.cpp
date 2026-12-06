/* 
 * Project Simon Memory Game
 * Author: Jonny, Tom, Nico
 * Date: 11/22/26
 * For comprehensive documentation and examples, please visit:
 * https://docs.particle.io/firmware/best-practices/firmware-template/
 */

// Include Particle Device OS APIs
#include "Particle.h"
#include "neopixel.h"

// Let Device OS manage the connection to the Particle Cloud
SYSTEM_MODE(AUTOMATIC);

// Run the application and system concurrently in separate threads
SYSTEM_THREAD(ENABLED);

// Show system, cloud connectivity, and application logs over USB
// View logs with CLI using 'particle serial monitor --follow'
SerialLogHandler logHandler(LOG_LEVEL_INFO);

// setup() runs once, when the device is first turned on
// These lines of code should appear AFTER the #include statements, and before
// the setup() function.
// IMPORTANT: Set pixel COUNT, PIN and TYPE
int PIXEL_COUNT = 4;
#define PIXEL_PIN SPI // Only use SPI or SPI1 on Photon 2 (SPI is MO or S0 pin; SPI1 is D2)
// NOTE: On the Photon 2, this must be a compiler constant!
int PIXEL_TYPE = WS2812;

Adafruit_NeoPixel strip = Adafruit_NeoPixel(PIXEL_COUNT, PIXEL_PIN, PIXEL_TYPE);

int num = 255;

// ---------- Buttons ----------
const pin_t RED_BUTTON   = D3;
const pin_t GREEN_BUTTON = D4;
const pin_t BLUE_BUTTON  = D5;
const pin_t YELLOW_BUTTON = D7;

// ---------- Levels: each char is the color to light, in order ----------
const char EASY[]   = {'R', 'G', 'B', 'Y', 'G'};
const char MEDIUM[] = {'R', 'G', 'B', 'Y', 'B', 'G', 'R', 'B'};
const char HARD[]   = {'B', 'R', 'G', 'G', 'Y', 'B', 'R', 'R', 'Y', 'G'};
const int MAX_LEN = 16;
static_assert(sizeof(EASY) <= MAX_LEN && sizeof(MEDIUM) <= MAX_LEN && sizeof(HARD) <= MAX_LEN, "raise MAX_LEN");

const char* pattern = nullptr;  // the chosen level
int patternLen = 0;
bool gameOver = false;

// ---------- LED output ----------
void illuminate(char color, int onMs = 500) {
  int pixel;
  uint32_t rgb;
  switch (color) {
    case 'R': pixel = 0; rgb = strip.Color(0, num, 0); break;
    case 'G': pixel = 1; rgb = strip.Color(num, 0, 0); break;
    case 'B': pixel = 2; rgb = strip.Color(0, 0, num); break;
    case 'Y': pixel = 3; rgb = strip.Color(num, num, 0); break;
    default: return;
  }
  strip.setPixelColor(pixel, rgb);
  strip.show();
  delay(onMs);
  strip.setPixelColor(pixel, strip.Color(0, 0, 0));
  strip.show();
  delay(250);  // short gap so a repeated color reads as two flashes
}

// Wait for one button press, debounce it, and wait for release.
char waitForButton() {
  const pin_t pins[] = {RED_BUTTON, GREEN_BUTTON, BLUE_BUTTON, YELLOW_BUTTON};
  const char colors[] = {'R', 'G', 'B', 'Y'};

  while (true) {
    for (size_t i = 0; i < sizeof(pins) / sizeof(pins[0]); ++i) { 
    // the condition of the for loop takes the size of the array (6 bytes)
    // and then divides it by the first element which is 2 bytes to get the size of the array
      if (digitalRead(pins[i]) == HIGH) {
        delay(25); // this is for ruling out a bounce potentially occuring on the button
        if (digitalRead(pins[i]) == HIGH) {
          while (digitalRead(pins[i]) == HIGH) {
            delay(10);
          }
          delay(25);
          return colors[i];
        }
      }
    }
    delay(10);
  }
}

// Read up to `count` button presses into temp[].
int readSequence(char temp[], int count) {
  for (int i = 0; i < count; ++i) {
    temp[i] = waitForButton();
  }
  return count;
}

// The third loop: walk temp[] and expected[] (the level's pattern) together
// for tempLen entries. Return false at the first mismatch, true if all match.
bool checkInput(const char expected[], const char temp[], int tempLen) {
  for(int i = 0; i < tempLen; ++i){
    if(temp[i] != expected[i]){
      return false;
    }
  }
  return true;
}

void blink(int blinks, int ms = 20){
  for(int i = 0; i < blinks; ++i){
    strip.setPixelColor(0, strip.Color(0, 255, 0));
    strip.show();
    strip.setPixelColor(1, strip.Color(255, 0, 0));
    strip.show();
    strip.setPixelColor(2, strip.Color(0, 0, 255));
    strip.show();
    strip.setPixelColor(3, strip.Color(255, 255, 0));
    strip.show();
    delay(ms);
    strip.setPixelColor(0, strip.Color(0, 0, 0));
    strip.show();
    strip.setPixelColor(1, strip.Color(0, 0, 0));
    strip.show();
    strip.setPixelColor(2, strip.Color(0, 0, 0));
    strip.show();
    strip.setPixelColor(3, strip.Color(0, 0, 0));
    strip.show();
    delay(ms);
  }
}

// Blinks sharply every time when successful
void congratulate() {
  Log.info("Congratulations, you passed this level!");
  blink(10);
}

// Feedback for a wrong button; the game terminates right after this.
void handleWrongInput() {
  Log.info("Incorrect button pressed, you lose!");
  blink(1);
}

// Called by the Particle Cloud function; returns -1 for invalid/repeated requests.
int selectLevel(String level) {
  if (pattern != nullptr || gameOver) {
    return -1;
  }

  if (level == "easy") {
    pattern = EASY;
    patternLen = sizeof(EASY);
  } else if (level == "medium") {
    pattern = MEDIUM;
    patternLen = sizeof(MEDIUM);
  } else if (level == "hard") {
    pattern = HARD;
    patternLen = sizeof(HARD);
  } else {
    return -1;
  }

  Log.info("Selected %s level.", level.c_str());
  return 1;
}

void setup() {
  Particle.function("selectLevel", selectLevel);
  pinMode(RED_BUTTON, INPUT_PULLDOWN);
  pinMode(GREEN_BUTTON, INPUT_PULLDOWN);
  pinMode(BLUE_BUTTON, INPUT_PULLDOWN);
  pinMode(YELLOW_BUTTON, INPUT_PULLDOWN);
  strip.begin();
  if (!Particle.function("selectLevel", selectLevel)) {
    Log.error("Failed to register selectLevel cloud function.");
  }
  Log.info("Simon ready. Choose a level from the level selector.");
}

void endGame() {
  pattern = nullptr;   // allows selectLevel() to accept a new level
  patternLen = 0;
}

void loop() {
  if (gameOver || pattern == nullptr) return;

  char temp[MAX_LEN];  // temporary array for the user's repeated sequence
  int i = 0;           // first iterator: how many steps this round shows

  // First loop: ends when the iterator equals the array length.
  do {
    i++;

    // Second loop: play the first i steps of the pattern.
    for (int j = 0; j < i; j++) {
      illuminate(pattern[j]);
    }

    int tempLen = readSequence(temp, i);

    if (!checkInput(pattern, temp, tempLen)) {
      handleWrongInput();
      endGame();  // terminate
      return;
    }
  } while (i != patternLen);

  congratulate();
  endGame();
}
