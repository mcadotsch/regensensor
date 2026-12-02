// ServoWindow.h – Servo, der eine Abdeckung/ein Fenster öffnet und schließt

#ifndef SERVO_WINDOW_H    // Include-Guard
#define SERVO_WINDOW_H    // Include-Guard setzen

#include <Arduino.h>      // Arduino-Grundtypen

namespace ServoWindow {           // Namespace statt Klasse: es gibt nur einen Servo
  void begin();                   // Servo anschließen (einmalig in setup())
  void update(bool raining);      // Fährt den Servo nur, wenn sich der Regenzustand geändert hat
}

#endif                    // Ende Include-Guard
