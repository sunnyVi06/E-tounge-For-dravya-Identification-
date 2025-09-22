#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD at I2C address 0x27 (change with an I2C scanner if needed)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor pins
#define PH_PIN A0
#define TDS_PIN A1
#define E1_PIN A2
#define E2_PIN A3
#define E3_PIN A4
#define E4_PIN A5

// Globals
float pHValue, tdsValue;
float e1Volt, e2Volt, e3Volt, e4Volt;
String herb = "Unknown";
String taste = "----";

void setup() {
  Serial.begin(9600);   // Start Serial Monitor
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("E-Tongue Demo");
  delay(2000);
}

void loop() {
  // Read raw analog values
  int phRaw = analogRead(PH_PIN);
  int tdsRaw = analogRead(TDS_PIN);
  int e1 = analogRead(E1_PIN);
  int e2 = analogRead(E2_PIN);
  int e3 = analogRead(E3_PIN);
  int e4 = analogRead(E4_PIN);

  // Convert to voltages
  float phVolt = phRaw * (5.0 / 1023.0);
  float tdsVolt = tdsRaw * (5.0 / 1023.0);
  e1Volt = e1 * (5.0 / 1023.0);
  e2Volt = e2 * (5.0 / 1023.0);
  e3Volt = e3 * (5.0 / 1023.0);
  e4Volt = e4 * (5.0 / 1023.0);

  // Convert to sensor values (approximate — calibrate later)
pHValue = (7-phVolt)+1.2;
  tdsValue = (133.42 * tdsVolt * tdsVolt * tdsVolt 
              - 255.86 * tdsVolt * tdsVolt 
              + 857.39 * tdsVolt) * 0.5;

  // Herb identification (simple rule-based demo)
  herb = "Unknown";
  taste = "----";
  if (pHValue > 2.5 && pHValue < 3.5 && tdsValue < 600 && e1Volt > 1.0 && e2Volt < 2.0) {
    herb = "Amla";
    taste = "Sour, Astringent";
  }
  else if (pHValue > 6.8 && pHValue < 7.1 && tdsValue < 390 && e3Volt > 1.5) {
    herb = "normal water ";
    taste = "neutral";
  }
  else if (pHValue > 4.5 && pHValue < 5.5 && tdsValue > 1000 && e4Volt > 1.2) {
    herb = "lemon with water ";
    taste = " sour";
  }

  // ----------------------
  // Serial Monitor Output
  // ----------------------
  Serial.println("================================");
  Serial.print("pH: "); Serial.print(pHValue, 2);
  Serial.print(" | TDS: "); Serial.print(tdsValue, 0); Serial.println(" ppm");

  Serial.print("E1: "); Serial.print(e1Volt, 2); Serial.print(" V  ");
  Serial.print("E2: "); Serial.print(e2Volt, 2); Serial.println(" V");
  Serial.print("E3: "); Serial.print(e3Volt, 2); Serial.print(" V  ");
  Serial.print("E4: "); Serial.print(e4Volt, 2); Serial.println(" V");

  Serial.print("Herb Detected: "); Serial.println(herb);
  Serial.print("Taste Profile: "); Serial.println(taste);
  Serial.println("================================\n");

  // ----------------------
  // LCD Display (optional for demo)
  // ----------------------
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Herb: ");
  lcd.setCursor(6,0); lcd.print(herb);
  lcd.setCursor(0,1); lcd.print("pH:"); lcd.print(pHValue,1);
  lcd.print(" TDS:"); lcd.print(tdsValue,0);

  delay(4000);  // Wait before next reading
}