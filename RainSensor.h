// RainSensor.h – Schnittstelle zum Regensensor

#ifndef RAIN_SENSOR_H     // Include-Guard
#define RAIN_SENSOR_H     // Include-Guard setzen

#include <Arduino.h>      // Arduino-Grundtypen

namespace RainSensor {            // Namespace statt Klasse: es gibt nur einen Sensor
  void begin();                   // Pins konfigurieren (einmalig in setup())
  int  readPercent();             // Messen und Feuchtigkeit in % zurückgeben (0 = trocken, 100 = nass)
  bool isRaining(int percent);    // true, wenn der Prozentwert die Regen-Schwelle erreicht
}

#endif                    // Ende Include-Guard
