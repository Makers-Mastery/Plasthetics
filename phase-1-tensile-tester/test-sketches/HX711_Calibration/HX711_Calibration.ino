/*
  HX711 Load Cell Calibration Script
  -----------------------------------
  Based on the official calibration procedure from the HX711 library:
  https://github.com/bogde/HX711

  Wiring matches the Tensile Testing Machine PCB:
    DT  -> A0
    SCK -> A1

  HOW TO USE (via Serial Monitor, 9600 baud, "No line ending" or "Newline" is fine):

  1. Power up the board with ONLY the hook/eye-bolt attached (no water yet).
     The sketch will automatically tare on startup.

  2. Hang a known weight (e.g. a jug filled to a known liter amount) and let
     it settle.

  3. In the Serial Monitor, type the known weight in kg and press Enter
     (e.g. type "4" for a 4L jug, since 1L of water ~= 1kg).
     The sketch will take 10 averaged raw readings and print/store the pair.

  4. Repeat step 2-3 for each weight in your test sequence (e.g. 22, 20, 18
     ... down to 4, or however you want to order your passes).

  5. At any point, type 't' and press Enter to re-tare (e.g. between passes,
     with just the hook/empty jug attached).

  6. When you're done collecting points, type 'c' and press Enter.
     The sketch will run a linear regression across all recorded points and
     print the calibration factor to use in your main code's
     `calibrationFactor` #define.

  7. Type 'p' at any time to print all recorded points so far.
*/

#include <HX711.h>

#define DTPin A0
#define SCKPin A1

HX711 scale;

const int MAX_POINTS = 30;
float knownWeights[MAX_POINTS];
float rawReadings[MAX_POINTS];
int pointCount = 0;

void setup()
{
  Serial.begin(9600);
  while (!Serial) { ; }

  scale.begin(DTPin, SCKPin);

  // Step 1 of the GitHub instructions: set_scale() with no parameter
  scale.set_scale();

  Serial.println(F("HX711 Calibration"));
  Serial.println(F("================="));
  Serial.println(F("Taring now with hook/empty fixture attached..."));

  // Step 2 of the GitHub instructions: tare() with no parameter
  // (using an averaged tare for a more stable zero point)
  scale.tare(20);

  Serial.println(F("Tare complete. Zero point set."));
  Serial.println();
  Serial.println(F("Commands:"));
  Serial.println(F("  <number>  -> record a known weight in kg (e.g. 4)"));
  Serial.println(F("  t         -> re-tare"));
  Serial.println(F("  p         -> print all recorded points"));
  Serial.println(F("  c         -> calculate calibration factor from all points"));
  Serial.println();
}

void loop()
{
  if (Serial.available() > 0)
  {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 0)
    {
      return;
    }

    if (input.equalsIgnoreCase("t"))
    {
      Serial.println(F("Re-taring..."));
      scale.tare(20);
      Serial.println(F("Tare complete."));
    }
    else if (input.equalsIgnoreCase("p"))
    {
      printPoints();
    }
    else if (input.equalsIgnoreCase("c"))
    {
      calculateCalibrationFactor();
    }
    else
    {
      float weight = input.toFloat();

      if (weight <= 0)
      {
        Serial.println(F("Please enter a positive number of kg, or use t/p/c."));
        return;
      }

      if (pointCount >= MAX_POINTS)
      {
        Serial.println(F("Max points reached. Type 'c' to calculate, or restart to clear."));
        return;
      }

      // Step 3 of the GitHub instructions: get_units(10) with the known weight on the scale
      float raw = scale.get_units(10);

      knownWeights[pointCount] = weight;
      rawReadings[pointCount] = raw;
      pointCount++;

      Serial.print(F("Recorded point "));
      Serial.print(pointCount);
      Serial.print(F(": "));
      Serial.print(weight, 3);
      Serial.print(F(" kg -> raw reading "));
      Serial.println(raw, 3);
    }
  }
}

void printPoints()
{
  if (pointCount == 0)
  {
    Serial.println(F("No points recorded yet."));
    return;
  }

  Serial.println(F("Recorded points (kg, raw):"));
  for (int i = 0; i < pointCount; i++)
  {
    Serial.print(F("  "));
    Serial.print(knownWeights[i], 3);
    Serial.print(F(", "));
    Serial.println(rawReadings[i], 3);
  }
}

void calculateCalibrationFactor()
{
  if (pointCount < 2)
  {
    Serial.println(F("Need at least 2 points for a regression. Record more points first."));
    Serial.println(F("(With only 1 point, you can still do the basic GitHub method:"));
    Serial.println(F(" calibrationFactor = raw_reading / known_weight)"));
    return;
  }

  // Simple linear regression (least squares) forcing a best-fit line:
  // raw = slope * weight + intercept
  float sumX = 0, sumY = 0, sumXY = 0, sumXX = 0;

  for (int i = 0; i < pointCount; i++)
  {
    sumX += knownWeights[i];
    sumY += rawReadings[i];
    sumXY += knownWeights[i] * rawReadings[i];
    sumXX += knownWeights[i] * knownWeights[i];
  }

  float n = pointCount;
  float slope = (n * sumXY - sumX * sumY) / (n * sumXX - sumX * sumX);
  float intercept = (sumY - slope * sumX) / n;

  Serial.println();
  Serial.println(F("=== Calibration Result ==="));
  Serial.print(F("Points used: "));
  Serial.println(pointCount);
  Serial.print(F("Best-fit line: raw = "));
  Serial.print(slope, 4);
  Serial.print(F(" * kg + "));
  Serial.println(intercept, 4);
  Serial.println();
  Serial.print(F("Use this in your main code:"));
  Serial.println();
  Serial.print(F("#define calibrationFactor "));
  Serial.println(slope, 4);
  Serial.println();
  Serial.println(F("(intercept should be close to 0 if your tare was clean;"));
  Serial.println(F(" a large intercept suggests re-taring or checking your rig)"));
}
