// ServoWindow.cpp – Umsetzung der Servo-Steuerung
//
// Basiert auf dem Arduino-Beispiel "Sweep" von BARRAGAN <http://barraganstudio.com>
// (Public Domain, modifiziert 8. Nov 2013 von Scott Fitzgerald)
// https://www.arduino.cc/en/Tutorial/LibraryExamples/Sweep

#include <Servo.h>        // Servo-Bibliothek zum Ansteuern des Servomotors
#include "ServoWindow.h"  // eigene Schnittstelle
#include "Config.h"       // Pin, Winkel, Zeiten

namespace ServoWindow {

namespace {                         // nur in dieser Datei sichtbar
  Servo servo;                      // Servo-Objekt (die meisten Boards erlauben ca. 12)
  uint8_t currentPos = SERVO_POS_OPEN;  // aktuelle Position in Grad; Start = offen
  bool    closed     = false;       // merkt sich, ob schon geschlossen wurde (Start: nicht geschlossen)

  // Fährt in 1-Grad-Schritten von der aktuellen Position zum Zielwinkel
  void moveTo(uint8_t target) {
    while (currentPos != target) {                  // solange das Ziel nicht erreicht ist
      currentPos += (currentPos < target) ? 1 : -1; // einen Grad in Richtung Ziel
      servo.write(currentPos);                      // Servo auf neue Position setzen
      delay(SERVO_STEP_MS);                         // warten, bis der Servo die Position erreicht hat
    }
  }
}  // anonymer Namespace

void begin() {
  servo.attach(PIN_SERVO);          // Servo an seinen Pin anhängen
}

void update(bool raining) {
  if (raining && !closed) {         // es regnet, aber noch nicht geschlossen
    moveTo(SERVO_POS_CLOSED);       // schließen (0 -> 90 Grad)
    closed = true;                  // Zustand merken
  } else if (!raining && closed) {  // Regen vorbei, aber noch geschlossen
    moveTo(SERVO_POS_OPEN);         // öffnen (90 -> 0 Grad)
    closed = false;                 // Zustand merken
  }
  // sonst: Zustand unverändert -> Servo bleibt stehen
}

}  // namespace ServoWindow
