/*
  Endstop input test for the Red HX711 PCB (2026-10-26).
  Flash to the Nano in place of the main sketch, open the Serial Monitor at 9600 baud,
  and press/release each endstop. Prints the raw pin levels every 250 ms.
  Does NOT talk to the ATtiny, so the motor stays still.

  J2 pin 2 = ENDSTOP1 = D9, J3 pin 2 = ENDSTOP2 = D10 (pin 1 = +5 V, pin 3 = GND).
  With the fail-safe wiring (white = COM to pin 2, black = NC to pin 3):
    released -> LOW, pressed or unplugged -> HIGH.
*/

#define endStop1Pin 9
#define endStop2Pin 10
#define enablePin 13

void setup() {
  Serial.begin(9600);
  pinMode(enablePin, OUTPUT);
  digitalWrite(enablePin, HIGH); //keep the stepper driver disabled during the test
  pinMode(endStop1Pin, INPUT_PULLUP);
  pinMode(endStop2Pin, INPUT_PULLUP);
  Serial.println(F("Endstop test. HIGH = pressed or unplugged, LOW = released (fail-safe wiring)"));
}

void loop() {
  Serial.print(F("J2 (D9): "));
  Serial.print(digitalRead(endStop1Pin) ? F("HIGH") : F("LOW "));
  Serial.print(F("   J3 (D10): "));
  Serial.println(digitalRead(endStop2Pin) ? F("HIGH") : F("LOW "));
  delay(250);
}
