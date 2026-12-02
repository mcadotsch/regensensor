// Regensensor.ino – Regensensor steuert einen Servo (z. B. Fenster/Abdeckung schließen bei Regen)
//
// Dateien in diesem Sketch-Ordner:
//   Config.h          - Pins, Schwellwert, Winkel, Zeiten
//   RainSensor.h/.cpp - Regensensor messen
//   ServoWindow.h/.cpp- Servo fahren
//   README.md         - Ablaufdiagramm und Verdrahtung

#include "Config.h"       // Einstellungen
#include "RainSensor.h"   // Regensensor-Modul
#include "ServoWindow.h"  // Servo-Modul

void setup() {
  Serial.begin(SERIAL_BAUD);   // serielle Schnittstelle für die Ausgabe starten
  RainSensor::begin();         // Sensor-Pins konfigurieren
  ServoWindow::begin();        // Servo anschließen
}

void loop() {
  int  percent = RainSensor::readPercent();       // Feuchtigkeit messen (0..100 %)
  bool raining = RainSensor::isRaining(percent);  // Regen ja/nein anhand der Schwelle

  ServoWindow::update(raining);                   // Servo nur bei Zustandswechsel bewegen

  Serial.print("Raining: ");                      // Text ausgeben
  Serial.println(raining ? "yes" : "no");         // Regenstatus als "yes"/"no"
  Serial.print("Moisture: ");                     // Text ausgeben
  Serial.print(percent);                          // gemessene Feuchtigkeit
  Serial.println("%");                            // Einheit und Zeilenumbruch

  delay(LOOP_DELAY_MS);                           // 1 s warten bis zur nächsten Messung
}
