# Regensensor – Regenerkennung mit Servo

Misst alle ~1 s die Feuchtigkeit mit einem Regensensor. Ab **80 %** gilt es als Regen und der Servo
fährt von 0° auf 90° (z. B. Abdeckung schließen). Ist der Regen vorbei, fährt er zurück auf 0°.
Der Servo bewegt sich nur bei einem Zustandswechsel. Der Status wird per Serial (9600 Baud) ausgegeben.

## Dateien

| Datei | Aufgabe |
|---|---|
| `Regensensor.ino` | `setup()` / `loop()` – verbindet die Module |
| `Config.h` | Pins, Schwellwert, Winkel, Zeiten |
| `RainSensor.h/.cpp` | Sensor einschalten, messen, in % umrechnen |
| `ServoWindow.h/.cpp` | Servo in 1°-Schritten fahren, Zustand merken |

## Ablauf

```mermaid
flowchart TD
    A([Start]) --> B["<b>setup()</b><br/>Serial 9600 starten · Sensor-Pins setzen<br/>Servo an Pin 9 anhängen"]
    B --> C["<b>Messen</b><br/>Sensor an (D2 HIGH) → 10 ms warten<br/>Analogwert lesen (A1, 0..1023) → Sensor aus"]
    C --> G["<b>Umrechnen</b><br/>1023 → 0 %, 0 → 100 % Feuchtigkeit"]
    G --> H{"Feuchtigkeit<br/>≥ 80 % ?"}
    H -- "Ja: Regen" --> I{"Servo schon<br/>geschlossen?"}
    H -- "Nein: trocken" --> J{"Servo schon<br/>offen?"}
    I -- Nein --> K["Servo 0° → 90°<br/>1°-Schritte, je 15 ms"]
    J -- Nein --> L["Servo 90° → 0°<br/>1°-Schritte, je 15 ms"]
    I -- Ja --> M
    J -- Ja --> M
    K --> M["<b>Serial-Ausgabe</b><br/>Raining: yes/no · Moisture: xx %"]
    L --> M
    M --> N["1000 ms warten"]
    N --> C
```

## Verdrahtung

| Pin | Verbunden mit |
|---|---|
| D2 | Versorgung (VCC) des Regensensors (wird nur zum Messen eingeschaltet) |
| D3 | Digitalausgang des Regensensors (als Eingang gesetzt, aktuell nicht ausgewertet) |
| A1 | Analogausgang des Regensensors |
| D9 | Signalleitung des Servos |

## Anpassen

Alle Werte stehen in `Config.h` (Schwelle `RAIN_THRESHOLD`, Winkel, Geschwindigkeit `SERVO_STEP_MS`, Pins).
