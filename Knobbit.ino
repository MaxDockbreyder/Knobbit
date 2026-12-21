/*
  Knobbit USB Media Control Macropad | Pro Micro (ATmega32U4)
  Requires HID-Project by NicoHood.

  Each media switch connects its digital pin to the shared GND when pressed.
  The KY-040 uses only SW and GND. Leave CLK, DT and VCC disconnected.
  The separate Reset button connects RST to GND and works entirely in hardware.
*/

#include <HID-Project.h>

constexpr uint32_t DEBOUNCE_MS = 20;

class MediaButton {
 public:
  MediaButton(uint8_t pin, ConsumerKeycode key) : pin_(pin), key_(key) {}

  void begin() {
    pinMode(pin_, INPUT_PULLUP);
    // A button held during startup must be released before its first command.
    rawPressed_ = digitalRead(pin_) == LOW;
    stablePressed_ = rawPressed_;
    changedAt_ = millis();
  }

  void update(uint32_t now) {
    const bool pressed = digitalRead(pin_) == LOW;

    // Every contact bounce restarts this button's timer only.
    if (pressed != rawPressed_) {
      rawPressed_ = pressed;
      changedAt_ = now;
    }

    // Debounce both edges. Unsigned subtraction also works across millis() wrap.
    if (rawPressed_ == stablePressed_ || now - changedAt_ < DEBOUNCE_MS) {
      return;
    }

    stablePressed_ = rawPressed_;
    if (stablePressed_) {
      // write() sends a complete key press and release. Holding never repeats.
      Consumer.write(key_);
    }
  }

 private:
  const uint8_t pin_;
  const ConsumerKeycode key_;
  bool rawPressed_;
  bool stablePressed_;
  uint32_t changedAt_;
};

MediaButton buttons[] = {
  {4, MEDIA_PLAY_PAUSE},  // KY-040 shaft push (SW)
  {5, MEDIA_NEXT},        // Mechanical switch 1
  {6, MEDIA_PREVIOUS}     // Mechanical switch 2
};

void setup() {
  for (MediaButton &button : buttons) {
    button.begin();
  }
  Consumer.begin();
}

void loop() {
  const uint32_t now = millis();
  for (MediaButton &button : buttons) {
    button.update(now);
  }
}
