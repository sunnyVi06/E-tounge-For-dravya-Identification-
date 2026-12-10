// =========================================================================
// 1. LIBRARIES & HARDWARE CONFIGURATION
// =========================================================================
#include <Wire.h>               // Enables I2C communication protocol
#include <LiquidCrystal_I2C.h>  // Controls the 16x2 I2C LCD display

// Initialize LCD at I2C address 0x27 with 16 columns and 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Define Analog Input Pins for each sensor/electrode
#define PH_PIN  A0  // pH sensor signal pin
#define TDS_PIN A1  // Total Dissolved Solids (TDS) sensor pin
#define E1_PIN  A2  //  (copper) Electrode 1
#define E2_PIN  A3  //  (alluminum) Electrode 2
#define E3_PIN  A4  //  (iron nail ) Electrode 3
#define E4_PIN  A5  //  (carbon) Electrode 4

// =========================================================================
// 2. GLOBAL VARIABLES
// =========================================================================
float pHValue, tdsValue;                  // Stores calculated pH and TDS (ppm)
float e1Volt, e2Volt, e3Volt, e4Volt;     // Stores electrode voltage readings
String herb = "Unknown";                  // Stores identified sample name
String taste = "----";                    // Stores predicted taste profile

// =========================================================================
// 3. SETUP (RUNS ONCE AT STARTUP)
// =========================================================================
void setup() {
  Serial.begin(9600);      // Start Serial communication for PC debugging
  
  lcd.init();              // Initialize the LCD hardware
  lcd.backlight();         // Turn on the LCD backlight
  lcd.clear();             // Clear any leftover characters on screen
  
  // Display startup welcome banner
  lcd.setCursor(0, 0);
  lcd.print("E-Tongue Demo");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);             // Pause 2 seconds so user can read startup message
}

// =========================================================================
// 4. MAIN LOOP (RUNS REPEATEDLY)
// =========================================================================
void loop() {
  
  // -----------------------------------------------------------------------
  // STEP A: Read Raw Analog Signals (0 to 1023)
  // Arduino's 10-bit ADC maps 0V–5V input signals into integers from 0–1023
  // -----------------------------------------------------------------------
  int phRaw  = analogRead(PH_PIN);
  int tdsRaw = analogRead(TDS_PIN);
  int e1Raw  = analogRead(E1_PIN);
  int e2Raw  = analogRead(E2_PIN);
  int e3Raw  = analogRead(E3_PIN);
  int e4Raw  = analogRead(E4_PIN);

  // -----------------------------------------------------------------------
  // STEP B: Convert Raw ADC Values to Actual Voltage (0.0V to 5.0V)
  // -----------------------------------------------------------------------
  float phVolt  = phRaw  * (5.0 / 1023.0);
  float tdsVolt = tdsRaw * (5.0 / 1023.0);
  e1Volt        = e1Raw  * (5.0 / 1023.0);
  e2Volt        = e2Raw  * (5.0 / 1023.0);
  e3Volt        = e3Raw  * (5.0 / 1023.0);
  e4Volt        = e4Raw  * (5.0 / 1023.0);

  // -----------------------------------------------------------------------
  // STEP C: Convert Voltages into Physical Sensor Units (pH & TDS ppm)
  // -----------------------------------------------------------------------
  // Approximate linear pH conversion (calibrate using pH 4.0 & 7.0 buffers)
  pHValue = (7.0 - phVolt) + 1.2;

  // Standard DFRobot cubic polynomial formula to convert voltage to TDS (ppm)
  tdsValue = (133.42 * tdsVolt * tdsVolt * tdsVolt 
            - 255.86 * tdsVolt * tdsVolt 
            + 857.39 * tdsVolt) * 0.5;

  // -----------------------------------------------------------------------
  // STEP D: Sample & Taste Classification (Rule-Based Decision Logic)
  // Compares live sensor values against preset threshold ranges
  // -----------------------------------------------------------------------
  herb  = "Unknown";
  taste = "----";

  if (pHValue > 2.5 && pHValue < 3.5 && tdsValue < 600 && e1Volt > 1.0 && e2Volt < 2.0) {
    herb  = "Amla";
    taste = "Sour, Astringent";
  } 
  else if (pHValue > 6.8 && pHValue < 7.1 && tdsValue < 390 && e3Volt > 1.5) {
    herb  = "Normal Water";
    taste = "Neutral";
  } 
  else if (pHValue > 4.5 && pHValue < 5.5 && tdsValue > 1000 && e4Volt > 1.2) {
    herb  = "Lemon Water";
    taste = "Sour";
  }

  // -----------------------------------------------------------------------
  // STEP E: Print Detailed Telemetry to Serial Monitor (PC)
  // -----------------------------------------------------------------------
  Serial.println("========================================");
  Serial.print("pH: ");      Serial.print(pHValue, 2);
  Serial.print(" | TDS: ");  Serial.print(tdsValue, 1); Serial.println(" ppm");
  
  Serial.print("Electrodes (V) -> E1: "); Serial.print(e1Volt, 2);
  Serial.print(" | E2: ");                Serial.print(e2Volt, 2);
  Serial.print(" | E3: ");                Serial.print(e3Volt, 2);
  Serial.print(" | E4: ");                Serial.println(e4Volt, 2);
  
  Serial.print("Detected Sample: "); Serial.print(herb);
  Serial.print(" | Taste: ");        Serial.println(taste);

  // -----------------------------------------------------------------------
  // STEP F: Update 16x2 LCD Display for Standalone Viewing
  // -----------------------------------------------------------------------
  lcd.clear();
  lcd.setCursor(0, 0);          // Row 1: Show identified sample
  lcd.print(herb);
  
  lcd.setCursor(0, 1);          // Row 2: Show taste profile
  lcd.print(taste);

  delay(1500);                  // Wait 1.5 seconds before next sensor scan
}
