#include <Servo.h>                         // Servo-Bibliothek zum Ansteuern des Servomotors

// ---------- Pins ----------
const uint8_t PIN_RAIN_DIGITAL = 3;        // Digitalausgang des Regensensors (wird nur als INPUT gesetzt, nicht ausgelesen)
const uint8_t PIN_RAIN_ANALOG  = 1;        // Analogausgang des Regensensors (A1)
const uint8_t PIN_SENSOR_POWER = 2;        // Versorgung des Sensors (nur zum Messen einschalten -> weniger Korrosion)
const uint8_t PIN_SERVO        = 9;        // Signalleitung des Servomotors

// ---------- Regensensor ----------
const int RAIN_RAW_DRY       = 1023;       // Analogwert bei trockenem Sensor
const int RAIN_RAW_WET       = 0;          // Analogwert bei komplett nassem Sensor
const int RAIN_THRESHOLD     = 80;         // ab diesem Feuchtewert (in %) gilt es als "regnet"
const int SENSOR_WARMUP_MS   = 10;         // Wartezeit nach dem Einschalten, bis der Messwert stabil ist

// ---------- Servo ----------
const int SERVO_POS_OPEN     = 0;          // Position in Grad, wenn es NICHT regnet
const int SERVO_POS_CLOSED   = 90;         // Position in Grad, wenn es regnet
const int SERVO_STEP_MS      = 15;         // Pause pro 1-Grad-Schritt (bestimmt die Fahrgeschwindigkeit)

// ---------- Programmablauf ----------
const unsigned long LOOP_DELAY_MS = 1000;  // Pause zwischen zwei Messungen
const long SERIAL_BAUD            = 9600;  // Baudrate der seriellen Ausgabe

// ---------- Zustand ----------
Servo myservo;                             // Servo-Objekt
int  currentPos = SERVO_POS_OPEN;          // aktuelle Servo-Position in Grad; Start = offen
bool isClosed   = false;                   // merkt sich, ob schon geschlossen wurde (Start: nicht geschlossen)

// Misst die Feuchtigkeit und gibt sie in Prozent zurueck (0 = trocken, 100 = nass)
int readRainPercent() {
  digitalWrite(PIN_SENSOR_POWER, HIGH);                  // Sensor einschalten
  delay(SENSOR_WARMUP_MS);                               // kurz warten, bis der Wert stabil ist
  int raw = analogRead(PIN_RAIN_ANALOG);                 // Rohwert lesen (0..1023)
  digitalWrite(PIN_SENSOR_POWER, LOW);                   // Sensor wieder ausschalten (schont die Elektroden)
  return map(raw, RAIN_RAW_DRY, RAIN_RAW_WET, 0, 100);   // umkehren: 1023 (trocken) -> 0 %, 0 (nass) -> 100 %
}

// Faehrt den Servo in 1-Grad-Schritten von der aktuellen Position zum Zielwinkel
void moveServoTo(int target) {
  while (currentPos != target) {                         // solange das Ziel nicht erreicht ist
    currentPos += (currentPos < target) ? 1 : -1;        // einen Grad in Richtung Ziel
    myservo.write(currentPos);                           // Servo auf neue Position setzen
    delay(SERVO_STEP_MS);                                // warten, bis der Servo die Position erreicht hat
  }
}

// Bewegt den Servo nur, wenn sich der Regenzustand geaendert hat
void updateServo(bool raining) {
  if (raining && !isClosed) {                            // es regnet, aber noch nicht geschlossen
    moveServoTo(SERVO_POS_CLOSED);                       // schliessen (0 -> 90 Grad)
    isClosed = true;                                     // Zustand merken
  } else if (!raining && isClosed) {                     // Regen vorbei, aber noch geschlossen
    moveServoTo(SERVO_POS_OPEN);                         // oeffnen (90 -> 0 Grad)
    isClosed = false;                                    // Zustand merken
  }
  // sonst: Zustand unveraendert -> Servo bleibt stehen
}

void setup() {
  Serial.begin(SERIAL_BAUD);                             // serielle Schnittstelle fuer die Ausgabe starten
  pinMode(PIN_RAIN_DIGITAL, INPUT);                      // Digitaleingang des Sensors (derzeit ungenutzt)
  pinMode(PIN_SENSOR_POWER, OUTPUT);                     // Sensor-Versorgung als Ausgang
  digitalWrite(PIN_SENSOR_POWER, LOW);                   // Sensor zunaechst ausschalten
  myservo.attach(PIN_SERVO);                             // Servo an seinen Pin anhaengen
}

void loop() {
  int  percent = readRainPercent();                      // Feuchtigkeit messen (0..100 %)
  bool raining = (percent >= RAIN_THRESHOLD);            // Regen ja/nein anhand der Schwelle

  updateServo(raining);                                  // Servo nur bei Zustandswechsel bewegen

  Serial.print("Raining: ");                             // Text ausgeben
  Serial.println(raining ? "yes" : "no");                // Regenstatus als "yes"/"no"
  Serial.print("Moisture: ");                            // Text ausgeben
  Serial.print(percent);                                 // gemessene Feuchtigkeit
  Serial.println("%");                                   // Einheit und Zeilenumbruch

  delay(LOOP_DELAY_MS);                                  // 1 s warten bis zur naechsten Messung
}
