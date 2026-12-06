// false: one button on D4 cycles the lights. true: D2/D3/D4 select a color.
const bool threeButtons = false;
const byte lightPins[] = {10, 11, 13};  // Red, yellow, green
const byte buttonPins[] = {threeButtons ? 2 : 4, 3, 4};
const byte buzzerPin = 7;
const byte buttonCount = threeButtons ? 3 : 1;
const unsigned long debounceMs = 30;
const unsigned long modeHoldMs = 1500;
const unsigned long yellowFlashMs = 150;
const unsigned long autoYellowMs = 2000;
const unsigned int modeChirpMs = 90;
const unsigned int autoSoundDelayMs = modeChirpMs + 50;

enum Light : byte { Red, Yellow, Green };
enum Mode : byte { Manual, Automatic, Silent, Off };

// Automatic play gives a yellow warning after green, just before red.
const byte nextAutoLight[] = {Green, Red, Yellow};

struct SoundStep {
  unsigned int frequencyHz;
  unsigned int beepMs;
  unsigned int nextDelayMs;  // Time between note starts; zero ends the sound.
};

const SoundStep redSound[] = {{1600, 110, 240}, {1600, 110, 1000}};
const SoundStep yellowSound[] = {{2500, 12, 500}, {2100, 15, 500}};
const SoundStep greenSound[] = {{1047, 85, 115}, {1319, 95, 125}, {1568, 220, 0}};

struct LightSound {
  const SoundStep *steps;
  byte count;
};

const LightSound sounds[] = {
  {redSound, sizeof(redSound) / sizeof(redSound[0])},
  {yellowSound, sizeof(yellowSound) / sizeof(yellowSound[0])},
  {greenSound, sizeof(greenSound) / sizeof(greenSound[0])}
};

byte currentLight = Red;
Mode mode = Manual;
bool tapPending = false;
unsigned long pressedAt = 0;
unsigned long lightStartedAt = 0;
unsigned long autoDurationMs = 0;
unsigned long lastStepAt = 0;
unsigned int nextStepDelay = 0;
byte soundStep = 0;
bool yellowFlashOn = false;
bool lastReading[buttonCount];
bool stableReading[buttonCount];
unsigned long lastChange[buttonCount];

void playSignalStep(unsigned long now) {
  const LightSound &sound = sounds[currentLight];
  const SoundStep &step = sound.steps[soundStep];
  if (currentLight == Yellow) {
    digitalWrite(lightPins[Yellow], HIGH);
    yellowFlashOn = true;
  }
  if (mode != Silent) tone(buzzerPin, step.frequencyHz, step.beepMs);
  lastStepAt = now;
  nextStepDelay = step.nextDelayMs;
  if (++soundStep == sound.count) soundStep = 0;
}

void showLight(byte nextLight, unsigned long now, unsigned int firstStepDelay = 0) {
  digitalWrite(lightPins[currentLight], LOW);
  noTone(buzzerPin);
  currentLight = nextLight;
  lightStartedAt = now;
  yellowFlashOn = false;
  if (currentLight != Yellow) digitalWrite(lightPins[currentLight], HIGH);
  if (mode == Automatic) {
    autoDurationMs = currentLight == Yellow ? autoYellowMs : random(2, 5) * 1000UL;
  }
  soundStep = 0;
  if (firstStepDelay == 0) {
    playSignalStep(now);
  } else {
    lastStepAt = now;
    nextStepDelay = firstStepDelay;
  }
}

void advanceMode(unsigned long now) {
  switch (mode) {
    case Manual:
      mode = Automatic;
      randomSeed(micros());
      showLight(Red, now, autoSoundDelayMs);
      break;
    case Automatic:
      mode = Silent;
      showLight(currentLight, now);
      break;
    case Silent:
      mode = Off;
      digitalWrite(lightPins[currentLight], LOW);
      noTone(buzzerPin);
      break;
    case Off:
      return;
  }
  tone(buzzerPin, 3000, modeChirpMs);
}

void setup() {
  pinMode(buzzerPin, OUTPUT);
  for (byte pin : lightPins) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  showLight(Red, millis());
  for (byte i = 0; i < buttonCount; ++i) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    lastReading[i] = stableReading[i] = digitalRead(buttonPins[i]);
  }
}

void loop() {
  const unsigned long now = millis();
  for (byte i = 0; i < buttonCount; ++i) {
    const bool reading = digitalRead(buttonPins[i]);
    if (reading != lastReading[i]) {
      lastReading[i] = reading;
      lastChange[i] = now;
    }
    if (reading != stableReading[i] && now - lastChange[i] >= debounceMs) {
      stableReading[i] = reading;
      if (threeButtons) {
        if (reading == LOW && i != currentLight) showLight(i, now);
      } else if (reading == LOW) {
        if (mode == Off) {
          mode = Manual;
          showLight(Red, now);
        } else {
          pressedAt = lastChange[i];
          tapPending = true;
        }
      } else if (tapPending) {
        tapPending = false;
        if (mode != Automatic) showLight((currentLight + 1) % 3, now);
      }
    }
    if (tapPending && reading == LOW && now - pressedAt >= modeHoldMs) {
      tapPending = false;
      advanceMode(now);
    }
  }
  if (mode == Off) return;
  if (mode == Automatic && now - lightStartedAt >= autoDurationMs) {
    showLight(nextAutoLight[currentLight], now);
  }
  if (yellowFlashOn && now - lastStepAt >= yellowFlashMs) {
    digitalWrite(lightPins[Yellow], LOW);
    yellowFlashOn = false;
  }
  if (nextStepDelay != 0 && now - lastStepAt >= nextStepDelay) playSignalStep(now);
}
