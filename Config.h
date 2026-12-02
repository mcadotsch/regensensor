// Config.h – zentrale Einstellungen (Pins, Schwellwert, Servo, Zeiten)

#ifndef CONFIG_H          // Include-Guard: verhindert doppeltes Einbinden
#define CONFIG_H          // Include-Guard setzen

#include <Arduino.h>      // Arduino-Grundtypen (uint8_t, ...)

// ---------- Pins ----------
const uint8_t PIN_RAIN_DIGITAL = 3;   // Digitalausgang des Regensensors (wird nur als INPUT gesetzt, nicht ausgelesen)
const uint8_t PIN_RAIN_ANALOG  = 1;   // Analogausgang des Regensensors (A1)
const uint8_t PIN_SENSOR_POWER = 2;   // Versorgung des Sensors (nur zum Messen einschalten -> weniger Korrosion)
const uint8_t PIN_SERVO        = 9;   // Signalleitung des Servomotors

// ---------- Regensensor ----------
const uint16_t RAIN_RAW_DRY      = 1023;  // Analogwert bei trockenem Sensor
const uint16_t RAIN_RAW_WET      = 0;     // Analogwert bei komplett nassem Sensor
const int      RAIN_THRESHOLD    = 80;    // ab diesem Feuchtewert (in %) gilt es als "regnet"
const uint16_t SENSOR_WARMUP_MS  = 10;    // Wartezeit nach dem Einschalten, bis der Messwert stabil ist

// ---------- Servo ("Fenster / Abdeckung") ----------
const uint8_t  SERVO_POS_OPEN    = 0;     // Position in Grad, wenn es NICHT regnet
const uint8_t  SERVO_POS_CLOSED  = 90;    // Position in Grad, wenn es regnet
const uint16_t SERVO_STEP_MS     = 15;    // Pause pro 1-Grad-Schritt (bestimmt die Fahrgeschwindigkeit)

// ---------- Programmablauf ----------
const uint32_t LOOP_DELAY_MS     = 1000;  // Pause zwischen zwei Messungen
const uint32_t SERIAL_BAUD       = 9600;  // Baudrate der seriellen Ausgabe

#endif                    // Ende Include-Guard
