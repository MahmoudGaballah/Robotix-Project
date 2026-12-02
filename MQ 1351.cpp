#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

// ---------- Pins ----------
const int MQ_PIN     = 34;
const int LED_GREEN  = 25;
const int LED_YELLOW = 26;
const int LED_RED    = 27;
const int BUZZER_PIN = 23;
const int SERVO_PIN  = 18;

// ---------- Thresholds (simulation values, recalibrate for real) ----------
const int GOOD_MAX     = 40;
const int MODERATE_MAX = 120;

// ---------- Window (servo) ----------
const int WINDOW_CLOSED_ANGLE = 0;
const int WINDOW_OPEN_ANGLE   = 90;
const int CLOSE_BELOW         = 100;   // lower than MODERATE_MAX on purpose
bool windowOpen = false;

Servo windowServo;

// ---------- OLED ----------
Adafruit_SSD1306 display(128, 64, &Wire, -1);

int readAverage() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(MQ_PIN);
    delay(10);
  }
  return sum / 10;
}

// Passive piezo: toggle the pin fast (about 2 kHz)
void beep(int ms) {
  unsigned long end = millis() + ms;
  while (millis() < end) {
    digitalWrite(BUZZER_PIN, HIGH);
    delayMicroseconds(250);
    digitalWrite(BUZZER_PIN, LOW);
    delayMicroseconds(250);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(MQ_PIN, ADC_11db);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  ESP32PWM::allocateTimer(0);
  windowServo.setPeriodHertz(50);
  windowServo.attach(SERVO_PIN, 500, 2400);
  windowServo.write(WINDOW_CLOSED_ANGLE);

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("MQ-135 starting");
  display.display();

  Serial.println("MQ-135 test started");
}

void loop() {
  int raw = readAverage();
  const char* status;

  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  if (raw < GOOD_MAX) {
    digitalWrite(LED_GREEN, HIGH);
    status = "GOOD";
  } else if (raw < MODERATE_MAX) {
    digitalWrite(LED_YELLOW, HIGH);
    status = "MODERATE";
  } else {
    digitalWrite(LED_RED, HIGH);
    beep(200);
    status = "BAD";
  }

  // Window control with a gap between open and close levels
  if (!windowOpen && raw >= MODERATE_MAX) {
    windowServo.write(WINDOW_OPEN_ANGLE);
    windowOpen = true;
  } else if (windowOpen && raw < CLOSE_BELOW) {
    windowServo.write(WINDOW_CLOSED_ANGLE);
    windowOpen = false;
  }

  Serial.print("Raw: ");
  Serial.print(raw);
  Serial.print(" | Air: ");
  Serial.print(status);
  Serial.print(" | Window: ");
  Serial.println(windowOpen ? "OPEN" : "CLOSED");

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Air Quality");
  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print("Raw:");
  display.println(raw);
  display.setCursor(0, 40);
  display.println(status);
  display.setTextSize(1);
  display.setCursor(0, 56);
  display.print("Window: ");
  display.print(windowOpen ? "OPEN" : "CLOSED");
  display.display();

  delay(500);
}