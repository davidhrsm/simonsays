// -------------------------
// PIN-DEFINITIONEN
// -------------------------
const int redLedPin    = 9;
const int greenLedPin  = 10;
const int yellowLedPin = 6;
const int blueLedPin   = 7;
int ledPins[4] = {greenLedPin, redLedPin, yellowLedPin, blueLedPin};

const int buzzerPin    = 8;
const int buttonPins[4] = {2, 3, 4, 5};

// -------------------------
// SPIELMELODIE
// -------------------------
int winMelody[8] = {262, 196, 196, 220, 196, 0, 247, 262};
int noteDuration[8] = {4, 8, 8, 4, 4, 4, 4, 4};

// -------------------------
// SPIELSTATUS
// -------------------------
enum game_state { show_sequence, player_input, round_won };
game_state state = show_sequence;

const int maxSequenceLength = 20;
int sequence[maxSequenceLength];
int sequenceLength = 0;

int currentStep;
int pressedButton;

bool currentButtonState[4];
bool lastButtonState[4];

// -------------------------
// SETUP & PIN-INITIALISIERUNG
// -------------------------
void setPins() {
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  pinMode(blueLedPin, OUTPUT);
  pinMode(yellowLedPin, OUTPUT);

  pinMode(buzzerPin, OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
}

void setup() {
  randomSeed(analogRead(A0));
  Serial.begin(9600);
  setPins();
}

// -------------------------
// LED-SEQUENZ & ANIMATION
// -------------------------
void showLedSequence() {
  // Neue Zufallstaste hinzufügen
  if (sequenceLength < maxSequenceLength) {
    sequence[sequenceLength] = random(0, 4);
    sequenceLength++;
  }

  // Sequenz abspielen
  for (int i = 0; i < sequenceLength; i++) {
    digitalWrite(ledPins[sequence[i]], HIGH);
    delay(500);
    digitalWrite(ledPins[sequence[i]], LOW);
    delay(50);
  }
  delay(200);
}

// Start-Animation zu Beginn einer Runde
void startAnimation() {
  for (int repeat = 0; repeat < 4; repeat++) {
    for (int i = 0; i < 4; i++) digitalWrite(ledPins[i], HIGH);
    delay(100);
    for (int i = 0; i < 4; i++) digitalWrite(ledPins[i], LOW);
  }
}

// Erfolgsmelodie bei gewonnener Runde
void success() {
  for (int i = 0; i < 4; i++) digitalWrite(ledPins[i], HIGH);

  for (int note = 0; note < 8; note++) {
    int duration = 1000 / noteDuration[note];
    tone(buzzerPin, winMelody[note], duration);
    delay(duration * 1.3);
  }

  for (int i = 0; i < 4; i++) digitalWrite(ledPins[i], LOW);
}

// -------------------------
// TASTENERKENNUNG
// -------------------------
void updateButtons() {
  for (int i = 0; i < 4; i++) {
    currentButtonState[i] = digitalRead(buttonPins[i]);
  }
}

void checkInput() {
  pressedButton = -1;
  updateButtons();

  // Fallende Flanke erkennen
  for (int i = 0; i < 4; i++) {
    if (currentButtonState[i] == LOW && lastButtonState[i] == HIGH) {
      pressedButton = i;
      break;
    }
  }

  if (pressedButton != -1) {
    if (pressedButton == sequence[currentStep]) {
      // Richtige Taste
      currentStep++;
      if (currentStep == sequenceLength) state = round_won;
    } else {
      // Falsche Taste
      currentStep = 0;
      sequenceLength = 0;
      digitalWrite(buzzerPin, HIGH);
      delay(150);
      digitalWrite(buzzerPin, LOW);
      state = show_sequence;
    }
  }

  // Letzten Buttonzustand aktualisieren
  for (int i = 0; i < 4; i++) lastButtonState[i] = currentButtonState[i];
}

// -------------------------
// MAIN LOOP
// -------------------------
void loop() {
  switch (state) {
    case show_sequence:
      delay(200);
      startAnimation();
      delay(500);
      showLedSequence();
      currentStep = 0;
      state = player_input;
      break;

    case player_input:
      checkInput();
      break;

    case round_won:
      delay(50);
      success();
      delay(200);
      state = show_sequence;
      break;
  }
}