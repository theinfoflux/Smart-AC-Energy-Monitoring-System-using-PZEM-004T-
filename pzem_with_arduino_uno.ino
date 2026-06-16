#include <PZEM004Tv30.h>
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#if defined(ESP32)
#error "Software Serial is not supported on the ESP32"
#endif
/* Use software serial for the PZEM
 * Pin 12 Rx (Connects to the Tx pin on the PZEM)
 * Pin 13 Tx (Connects to the Rx pin on the PZEM)
*/
#define PZEM_RX_PIN 12
#define PZEM_TX_PIN 13

SoftwareSerial pzemSWSerial(PZEM_RX_PIN, PZEM_TX_PIN);
PZEM004Tv30 pzem(pzemSWSerial);

// LCD Address (usually 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  lcd.begin();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("PZEM Energy");
  lcd.setCursor(0, 1);
  lcd.print("Meter");
  delay(2000);
}

void loop() {

  float voltage = pzem.voltage();
  float current = pzem.current();
  float power = pzem.power();
  float energy = pzem.energy();
  float frequency = pzem.frequency();
  float pf = pzem.pf();

  if (isnan(voltage) || isnan(current) || isnan(power) ||
      isnan(energy) || isnan(frequency) || isnan(pf)) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PZEM Error");
    Serial.println("Error reading PZEM");
    delay(2000);
    return;
  }

  // Serial Monitor Output
  Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");
  Serial.print("Current: "); Serial.print(current); Serial.println(" A");
  Serial.print("Power: "); Serial.print(power); Serial.println(" W");
  Serial.print("Energy: "); Serial.print(energy, 3); Serial.println(" kWh");
  Serial.print("Frequency: "); Serial.print(frequency, 1); Serial.println(" Hz");
  Serial.print("PF: "); Serial.println(pf);
  Serial.println();


 // ===== Screen 1 =====
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("V:");
    lcd.print(voltage,1);
    lcd.print("V");
    lcd.setCursor(9,0);
    lcd.print("I:");
    lcd.print(current,1);
    lcd.print("A");
    lcd.setCursor(0,1);
    lcd.print("P:");
    lcd.print(power,1);
    lcd.print("W");
    lcd.setCursor(9,1);
    lcd.print("PF:");
    lcd.print(pf,2);

    delay(6000);

    // ===== Screen 2 =====
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("E:");
    lcd.print(energy,3);
    lcd.print("kWh");

    lcd.setCursor(0,1);
    lcd.print("f:");
    lcd.print(frequency,1);
    lcd.print("Hz");

    delay(6000);

}
