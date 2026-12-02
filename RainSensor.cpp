// RainSensor.cpp – Umsetzung der Regensensor-Funktionen

#include "RainSensor.h"   // eigene Schnittstelle
#include "Config.h"       // Pins und Schwellwerte

namespace RainSensor {

void begin() {
  pinMode(PIN_RAIN_DIGITAL, INPUT);        // Digitaleingang des Sensors (derzeit ungenutzt)
  pinMode(PIN_SENSOR_POWER, OUTPUT);       // Sensor-Versorgung als Ausgang
  digitalWrite(PIN_SENSOR_POWER, LOW);     // Sensor zunächst ausschalten
}

int readPercent() {
  digitalWrite(PIN_SENSOR_POWER, HIGH);    // Sensor einschalten
  delay(SENSOR_WARMUP_MS);                 // kurz warten, bis der Wert stabil ist
  uint16_t raw = analogRead(PIN_RAIN_ANALOG);  // Rohwert lesen (0..1023)
  digitalWrite(PIN_SENSOR_POWER, LOW);     // Sensor wieder ausschalten (schont die Elektroden)

  // Rohwert umkehren: 1023 (trocken) -> 0 %, 0 (nass) -> 100 %
  return map(raw, RAIN_RAW_DRY, RAIN_RAW_WET, 0, 100);
}

bool isRaining(int percent) {
  return percent >= RAIN_THRESHOLD;        // Schwelle erreicht oder überschritten -> Regen
}

}  // namespace RainSensor
