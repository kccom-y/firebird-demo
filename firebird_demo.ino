const int BTN1 = 2;
const int BTN2 = 3;
const int BTN3 = 4;

const int BUZZER = 8;

const int PIN_R = 9;
const int PIN_G = 10;
const int PIN_B = 11;

int flame = A0;
int temp  = A1;

int val_flame;
int val_temp;

unsigned long lastBlink = 0;
const unsigned long BLINK_INTERVAL = 250;  // LED blink interval (ms)
bool ledState = false;                     // Current LED ON/OFF state

void setup() {
  pinMode(flame, INPUT);
  pinMode(temp, INPUT);

  // Buttons use internal pull-up resistors (pressed => LOW, released => HIGH)
  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);

  pinMode(BUZZER, OUTPUT);

  pinMode(PIN_R, OUTPUT);
  pinMode(PIN_G, OUTPUT);
  pinMode(PIN_B, OUTPUT);

  Serial.begin(9600);
  Serial.println("=== Debug Start ===");
}

void loop() {
  // Read sensors
  val_flame = analogRead(flame);
  val_temp  = analogRead(temp);

  // Convert analog temperature reading to a simplified value
  int value_temp = 5.0 * val_temp * 100.0 / 1024;

  // Debug output
  // Serial.println(val_flame);
  Serial.println(value_temp);

  // Read button states (NOTE: with INPUT_PULLUP, HIGH usually means "not pressed")
  bool b1 = (digitalRead(BTN1) == HIGH);
  bool b2 = (digitalRead(BTN2) == HIGH);
  bool b3 = (digitalRead(BTN3) == HIGH);

  /*
  // Example: Always alert when temperature exceeds threshold
  if (value_temp >= 25) {
    tone(BUZZER, 247);

    unsigned long now = millis();
    if (now - lastBlink >= BLINK_INTERVAL) {
      lastBlink = now;
      ledState = !ledState;  // Toggle LED state (ON <-> OFF)
    }

    if (ledState) {
      analogWrite(PIN_R, 255);
      analogWrite(PIN_G, 0);
      analogWrite(PIN_B, 0);
    } else {
      analogWrite(PIN_R, 0);
      analogWrite(PIN_G, 0);
      analogWrite(PIN_B, 0);
    }
  }
  */

  // Alert mode: if temperature >= 30 and BTN1 condition is met, beep and blink red
  if (value_temp >= 30 && b1) {
    tone(BUZZER, 247);
    // Serial.println("1");

    // Non-blocking blink logic using millis()
    unsigned long now = millis();
    if (now - lastBlink >= BLINK_INTERVAL) {
      lastBlink = now;
      ledState = !ledState;  // Toggle LED state (ON <-> OFF)
    }

    if (ledState) {
      analogWrite(PIN_R, 255);
      analogWrite(PIN_G, 0);
      analogWrite(PIN_B, 0);
    } else {
      analogWrite(PIN_R, 0);
      analogWrite(PIN_G, 0);
      analogWrite(PIN_B, 0);
    }

  } else if (b2) {
    // BTN2 mode: solid green, buzzer off
    // Serial.println("2");
    noTone(BUZZER);
    analogWrite(PIN_R, 0);
    analogWrite(PIN_G, 255);
    analogWrite(PIN_B, 0);

  } else if (b3) {
    // BTN3 mode: solid blue, buzzer off
    // Serial.println("3");
    noTone(BUZZER);
    analogWrite(PIN_R, 0);
    analogWrite(PIN_G, 0);
    analogWrite(PIN_B, 255);

  } else {
    // Default: everything off
    // Serial.println("0");
    noTone(BUZZER);
    analogWrite(PIN_R, 0);
    analogWrite(PIN_G, 0);
    analogWrite(PIN_B, 0);

    // Reset blink state
    ledState = false;
  }

  delay(100);
}
