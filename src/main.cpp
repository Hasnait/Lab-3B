#include <Arduino.h>


#define BUTTON_PIN 22
#define LED_PIN 23
#define ONBOARD_LED_PIN 2

#define ONE_SHOT_DELAY_US 5000000  // 5 seconds
#define BLINK_INTERVAL_US 500000   // 500 milliseconds

hw_timer_t *oneShotTimer;
hw_timer_t *blinkTimer;

volatile bool buttonPressed = false;
volatile bool timerFinished = false;
volatile bool blinkEvent = false;

bool ledState = false;
bool onboardLedState = false;


void IRAM_ATTR buttonOnISR() {
  buttonPressed = true;
}

// One-shot timer interrupt: only set a flag
void IRAM_ATTR oneShotTimerISR() {
  timerFinished = true;
}

// Periodic timer interrupt: only set a flag
void IRAM_ATTR blinkTimerISR() {
  blinkEvent = true;
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(ONBOARD_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLDOWN);

  // Both LEDs start OFF
  digitalWrite(LED_PIN, LOW);
  digitalWrite(ONBOARD_LED_PIN, LOW);

  // Button press creates a rising edge
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonOnISR, RISING);

  // One-shot timer: 1 MHz means 1 tick = 1 microsecond
  oneShotTimer = timerBegin(1000000);
  timerAttachInterrupt(oneShotTimer, &oneShotTimerISR);

  // Periodic timer for onboard LED
  blinkTimer = timerBegin(1000000);
  timerAttachInterrupt(blinkTimer, &blinkTimerISR);
  timerAlarm(blinkTimer, BLINK_INTERVAL_US, true, 0);
}

void loop() {
  // Start/restart the 5-second one-shot timer after button press
  if (buttonPressed) {
    buttonPressed = false;

    timerRestart(oneShotTimer);
    timerAlarm(oneShotTimer, ONE_SHOT_DELAY_US, false, 0);
  }

  // Toggle external LED after 5 seconds
  if (timerFinished) {
    timerFinished = false;

    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }

  // Blink onboard LED every 500 ms
  if (blinkEvent) {
    blinkEvent = false;

    onboardLedState = !onboardLedState;
    digitalWrite(ONBOARD_LED_PIN, onboardLedState);
  }
}