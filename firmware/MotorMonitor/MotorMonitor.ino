// MotorMonitor v0.4.1 - ESP32 DevKit V1
// Library: hd44780 by Bill Perry, I2Cexp backpack auto-detection.
// 3V3 -> 9730 ohms -> GPIO34 -> NTC -> GND.
// SW-420 DO -> GPIO19. LCD SDA/SCL -> GPIO21/22 (3.3 V logic).
#include <Arduino.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <math.h>
#include <string.h>

constexpr uint8_t NTC_PIN = 34, VIBRATION_PIN = 19;
constexpr uint8_t SDA_PIN = 21, SCL_PIN = 22;
constexpr float SUPPLY_MV = 3300.0f;
constexpr float SERIES_OHMS = 9730.0f;
constexpr float R25 = 10000.0f, BETA = 3950.0f;
constexpr uint32_t SAMPLE_MS = 10, REPORT_MS = 1000;
constexpr uint32_t DEBOUNCE_US = 10000;

hd44780_I2Cexp lcd;
bool lcdReady = false;
char previousRows[2][17] = {};
uint32_t lastSample = 0, lastReport = 0;
uint32_t sumMV = 0, samples = 0;

portMUX_TYPE vibrationMux = portMUX_INITIALIZER_UNLOCKED;
volatile uint32_t events = 0, lastEdge = 0;
volatile bool firstEdge = true;

void IRAM_ATTR vibrationISR() {
    const uint32_t now = micros();
    portENTER_CRITICAL_ISR(&vibrationMux);
    if (firstEdge || now - lastEdge >= DEBOUNCE_US) {
        firstEdge = false;
        lastEdge = now;
        ++events;
    }
    portEXIT_CRITICAL_ISR(&vibrationMux);
}

// Pad each row to erase old digits without clearing the entire LCD.
void writeRow(uint8_t row, const char *message) {
    if (!lcdReady || row >= 2) return;
    char padded[17];
    snprintf(padded, sizeof padded, "%-16.16s", message);
    if (strcmp(previousRows[row], padded) == 0) return;
    lcd.setCursor(0, row);
    lcd.print(padded);
    memcpy(previousRows[row], padded, sizeof padded);
}

void initializeLCD() {
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);
    int status = lcd.begin(16, 2);
    if (status != 0) {
        Serial.printf("LCD error %d. Serial monitoring continues.\n", status);
        return;
    }
    lcdReady = true;
    lcd.backlight();
    writeRow(0, "   INDUSTRIAL");
    writeRow(1, " MOTOR MONITOR");
    Serial.println("LCD ready");
}

float temperatureC(float mv) {
    // Reject near-rail readings before division or logarithm.
    if (mv <= 150.0f || mv >= 3050.0f) return NAN;
    const float resistance = SERIES_OHMS * mv / (SUPPLY_MV - mv);
    const float inverseK = 1.0f / 298.15f + logf(resistance / R25) / BETA;
    return 1.0f / inverseK - 273.15f;
}

void sampleTemperature(uint32_t now) {
    if (now - lastSample < SAMPLE_MS) return;
    lastSample = now;
    sumMV += analogReadMilliVolts(NTC_PIN);
    ++samples;
}

void reportSensorData(uint32_t now) {
    const uint32_t elapsed = now - lastReport;
    if (elapsed < REPORT_MS || samples == 0) return;
    lastReport = now;

    portENTER_CRITICAL(&vibrationMux);
    const uint32_t count = events;
    events = 0;
    portEXIT_CRITICAL(&vibrationMux);

    const float mv = float(sumMV) / samples;
    sumMV = 0;
    samples = 0;
    const float temp = temperatureC(mv);
    const float rate = count * 1000.0f / elapsed;

    char line[32];
    writeRow(0, " TEMP     VIB");
    Serial.printf("Voltage: %.3f V | Temperature: ", mv / 1000.0f);
    if (isfinite(temp)) {
        snprintf(line, sizeof line, "%5.1fC  %5.1f/s", temp, rate);
        Serial.printf("%.2f C", temp);
    } else {
        snprintf(line, sizeof line, "ERROR   %5.1f/s", rate);
        Serial.print("SENSOR ERROR");
    }
    writeRow(1, line);
    Serial.printf(" | Vibration: %.1f events/s\n", rate);
}

void setup() {
    Serial.begin(115200);
    Serial.println("Industrial Motor Monitor V0.4.1");
    initializeLCD();
    analogReadResolution(12);
    analogSetPinAttenuation(NTC_PIN, ADC_11db);
    pinMode(VIBRATION_PIN, INPUT);
    lastReport = lastSample = millis();
    attachInterrupt(digitalPinToInterrupt(VIBRATION_PIN), vibrationISR, RISING);
}

void loop() {
    const uint32_t now = millis();
    sampleTemperature(now);
    reportSensorData(now);
    delay(1);
}

