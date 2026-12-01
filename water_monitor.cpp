// =====================================================

// AUTHOR  : TECHBOY_SA
// PROJECT : SMART WATER LEVEL MONITOR & OVERFLOW ALARM

// =====================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int trig = 2;
int echo = 3;
int buzzer = 12;
int redled = 5;
int greenled = 6;
int button = 8;

const int emptyDistance = 20;
const int fullDistance = 6;

bool alarmLatched = false;
unsigned long muteEndTime = 0;

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(redled, OUTPUT);
  pinMode(greenled, OUTPUT);
  pinMode(button, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("   TECHBOY_SA   ");
  lcd.setCursor(0, 1);
  lcd.print(" Water Monitor  ");
  delay(2500);
  lcd.clear();
}

void loop() {
  // Stop the latched alarm when the Pin 8 push button is pressed
  if (digitalRead(button) == LOW) {
    alarmLatched = false;
    noTone(buzzer);
    muteEndTime = millis() + 5000;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" ALARM STOPPED  ");
    lcd.setCursor(0, 1);
    lcd.print("  System Reset  ");
    delay(800);
    lcd.clear();
  }

  // Send a 10-microsecond ultrasonic pulse
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 30000);
  int distance = duration * 0.034 / 2;

  int percent = 0;
  if (distance > 0) {
    percent = map(distance, emptyDistance, fullDistance, 0, 100);
    percent = constrain(percent, 0, 100);

    // Latch alarm ON when water hits fullDistance (after any 5s button cooldown)
    if (distance <= fullDistance && millis() > muteEndTime) {
      alarmLatched = true;
    }
  }

  // Display BOTH Percentage & Distance on Row 0
  lcd.setCursor(0, 0);
  lcd.print("Lvl:");
  lcd.print(percent);
  lcd.print("% ");

  lcd.setCursor(9, 0);
  lcd.print("D:");
  lcd.print(distance);
  lcd.print("cm   ");

  // Update LEDs, Buzzer, and Row 1 Status
  if (alarmLatched) {
    digitalWrite(greenled, LOW);
    digitalWrite(redled, HIGH);
    tone(buzzer, 1000);

    lcd.setCursor(0, 1);
    lcd.print("FULL! PRESS BTN ");
  } else {
    digitalWrite(greenled, HIGH);
    digitalWrite(redled, LOW);
    noTone(buzzer);

    lcd.setCursor(0, 1);
    lcd.print("Status: Filling ");
  }

  delay(150);
}
