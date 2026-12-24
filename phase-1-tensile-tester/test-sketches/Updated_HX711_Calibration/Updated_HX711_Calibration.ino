/*
  HX711 Load Cell Calibration Script
  -----------------------------------
  Based on the official calibration procedure from the HX711 library:
  https://github.com/bogde/HX711

  Wiring matches the Tensile Testing Machine PCB:
    DT  -> A0
    SCK -> A1

  HOW TO USE (via Serial Monitor, 9600 baud, "No line ending" or "Newline" is fine):

  NOTE: Opening the Serial Monitor resets the board. That clears every
  recorded point and re-tares with whatever is on the load cell at that
  moment, so open it once and leave it open for the whole session.

  1. Power up the board with ONLY the hook/eye-bolt attached (no water yet).
     The sketch will automatically tare on startup.

  2. Hang a known weight (e.g. a jug filled to a known liter amount) and let
     it settle.

  3. In the Serial Monitor, type the known weight in kg and press Enter
     (e.g. type "4" for a 4L jug, since 1L of water ~= 1kg).
     The sketch will take 10 averaged raw readings from the load cell and
     print/store the pair. "0" is allowed, to record the unloaded reading.

     Alternatively, type a known weight AND a raw value separated by a space
     (e.g. "12.55 107572") to record that exact pair directly, without
     taking a live reading from the load cell.

  4. Repeat step 2-3 for each weight in your test sequence (e.g. 22, 20, 18
     ... down to 4, or however you want to order your passes).

  5. At any point, type 't' and press Enter to re-tare (e.g. between passes,
     with just the hook/empty jug attached). Only re-tare with the same
     fixture-only load you started with: points recorded before and after a
     tare share one fit, so a tare with weight on skews the result.

  6. When you're done collecting points, type 'c' and press Enter.
     The sketch will run a linear regression across all recorded points and
     print the calibration factor to use in your main code's
     `calibrationFactor` #define. It also prints each point's error against
     the fitted line (in kg) and the R^2, so bad points stand out.

  7. Type 'p' at any time to print all recorded points so far (numbered).

  8. To fix a bad point without restarting the whole test, use 'r':
       r <point>                  -> remove that point entirely (points
                                       after it shift down by one number)
       r <point> <weight>         -> replace that point's known weight,
                                       and take a fresh live raw reading
       r <point> <weight> <raw>   -> replace that point's known weight AND
                                       raw value directly, no live reading

     Examples:
       r 4              removes point 4
       r 4 12.4         replaces point 4's weight with 12.400 and pulls a
                         new raw reading from the load cell right now
       r 7 15.6 138850  replaces point 7's weight with 15.600 and raw
                         value with 138850.000, no live reading taken

  9. Type 'clear' to delete all recorded points and start a new run
     (does not re-tare; use 't' for that).
*/

#include <HX711.h>

#define DTPin A0
#define SCKPin A1

HX711 scale;

const int MAX_POINTS = 30;
const int MAX_TOKENS = 4;
float knownWeights[MAX_POINTS];
float rawReadings[MAX_POINTS];
int pointCount = 0;

int splitTokens(String input, String tokens[], int maxTokens);
bool isNumber(const String &s);
void addPoint(float weight, bool useLiveRaw, float rawValue);
void removePoint(int index1Based);
void replacePoint(int index1Based, float weight, bool useLiveRaw, float rawValue);
void printPoints();
void calculateCalibrationFactor();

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
  Serial.println(F("  <weight>          -> record a point, live raw reading (0 allowed)"));
  Serial.println(F("  <weight> <raw>    -> record a point with an exact raw value"));
  Serial.println(F("  r <point>         -> remove that point"));
  Serial.println(F("  r <point> <w>     -> replace weight, live raw reading"));
  Serial.println(F("  r <point> <w> <raw> -> replace weight and raw exactly"));
  Serial.println(F("  t                 -> re-tare"));
  Serial.println(F("  p                 -> print all recorded points"));
  Serial.println(F("  c                 -> calculate calibration factor"));
  Serial.println(F("  clear             -> delete all recorded points"));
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

    String tokens[MAX_TOKENS];
    int tokenCount = splitTokens(input, tokens, MAX_TOKENS);

    if (tokenCount == 0)
    {
      return;
    }

    if (tokenCount == 1 && tokens[0].equalsIgnoreCase("t"))
    {
      Serial.println(F("Re-taring..."));
      scale.tare(20);
      Serial.println(F("Tare complete."));
    }
    else if (tokenCount == 1 && tokens[0].equalsIgnoreCase("p"))
    {
      printPoints();
    }
    else if (tokenCount == 1 && tokens[0].equalsIgnoreCase("c"))
    {
      calculateCalibrationFactor();
    }
    else if (tokenCount == 1 && tokens[0].equalsIgnoreCase("clear"))
    {
      pointCount = 0;
      Serial.println(F("All points cleared. Tare unchanged (type 't' to re-tare)."));
    }
    else if (tokens[0].equalsIgnoreCase("r"))
    {
      // r <point>              (2 tokens)  -> remove
      // r <point> <weight>     (3 tokens)  -> replace, live raw
      // r <point> <weight> <raw> (4 tokens) -> replace, exact raw
      if (tokenCount < 2 || tokenCount > 4)
      {
        Serial.println(F("Usage: r <point>  |  r <point> <weight>  |  r <point> <weight> <raw>"));
        return;
      }

      int idx = tokens[1].toInt();
      if (idx < 1 || idx > pointCount)
      {
        Serial.print(F("Point "));
        Serial.print(idx);
        Serial.print(F(" doesn't exist. Currently have "));
        Serial.print(pointCount);
        Serial.println(F(" point(s). Type 'p' to review."));
        return;
      }

      if (tokenCount == 2)
      {
        removePoint(idx);
        return;
      }

      if (!isNumber(tokens[2]) || (tokenCount == 4 && !isNumber(tokens[3])))
      {
        Serial.println(F("Weight and raw must be plain numbers (e.g. r 4 12.4 107572)."));
        return;
      }

      float weight = tokens[2].toFloat();
      if (weight < 0)
      {
        Serial.println(F("Weight can't be negative."));
        return;
      }

      if (tokenCount == 3)
      {
        replacePoint(idx, weight, true, 0);
      }
      else // tokenCount == 4
      {
        replacePoint(idx, weight, false, tokens[3].toFloat());
      }
    }
    else if ((tokenCount == 1 || tokenCount == 2) && isNumber(tokens[0]))
    {
      // <weight>            -> live raw reading
      // <weight> <raw>      -> exact raw value, no live reading
      float weight = tokens[0].toFloat();

      if (weight < 0)
      {
        Serial.println(F("Weight can't be negative."));
        return;
      }

      if (tokenCount == 2 && !isNumber(tokens[1]))
      {
        Serial.println(F("Raw value must be a plain number (e.g. 12.55 107572)."));
        return;
      }

      if (pointCount >= MAX_POINTS)
      {
        Serial.println(F("Max points reached. Type 'c' to calculate, or 'clear' to start over."));
        return;
      }

      if (tokenCount == 1)
      {
        addPoint(weight, true, 0);
      }
      else
      {
        addPoint(weight, false, tokens[1].toFloat());
      }
    }
    else
    {
      Serial.println(F("Input not recognized. See command list above."));
    }
  }
}

// Splits input on spaces into up to maxTokens strings. Returns the number of
// tokens found. Collapses repeated spaces (empty tokens are skipped).
int splitTokens(String input, String tokens[], int maxTokens)
{
  int count = 0;
  int start = 0;
  int len = input.length();

  while (start < len && count < maxTokens)
  {
    int spaceIndex = input.indexOf(' ', start);
    String token;

    if (spaceIndex == -1)
    {
      token = input.substring(start);
      start = len;
    }
    else
    {
      token = input.substring(start, spaceIndex);
      start = spaceIndex + 1;
    }

    token.trim();
    if (token.length() > 0)
    {
      tokens[count] = token;
      count++;
    }
  }

  return count;
}

// True if s is a plain decimal number: optional sign, digits, at most one '.'.
// toFloat() returns 0 for text, so without this check a typo would be
// recorded as a 0 kg point now that 0 is a valid weight.
bool isNumber(const String &s)
{
  int len = s.length();
  int i = 0;
  bool seenDigit = false;
  bool seenDot = false;

  if (len > 0 && (s[0] == '-' || s[0] == '+'))
  {
    i = 1;
  }

  for (; i < len; i++)
  {
    char ch = s[i];
    if (ch >= '0' && ch <= '9')
    {
      seenDigit = true;
    }
    else if (ch == '.' && !seenDot)
    {
      seenDot = true;
    }
    else
    {
      return false;
    }
  }

  return seenDigit;
}

void addPoint(float weight, bool useLiveRaw, float rawValue)
{
  float raw = useLiveRaw ? scale.get_units(10) : rawValue;

  knownWeights[pointCount] = weight;
  rawReadings[pointCount] = raw;
  pointCount++;

  Serial.print(F("Recorded point "));
  Serial.print(pointCount);
  Serial.print(F(": "));
  Serial.print(weight, 3);
  Serial.print(F(" kg -> raw reading "));
  Serial.print(raw, 3);
  Serial.println(useLiveRaw ? F(" (live)") : F(" (entered)"));
}

void removePoint(int index1Based)
{
  int idx = index1Based - 1;

  for (int i = idx; i < pointCount - 1; i++)
  {
    knownWeights[i] = knownWeights[i + 1];
    rawReadings[i] = rawReadings[i + 1];
  }
  pointCount--;

  Serial.print(F("Removed point "));
  Serial.print(index1Based);
  Serial.print(F(". "));
  Serial.print(pointCount);
  Serial.println(F(" point(s) remaining."));
}

void replacePoint(int index1Based, float weight, bool useLiveRaw, float rawValue)
{
  int idx = index1Based - 1;
  float raw = useLiveRaw ? scale.get_units(10) : rawValue;

  knownWeights[idx] = weight;
  rawReadings[idx] = raw;

  Serial.print(F("Replaced point "));
  Serial.print(index1Based);
  Serial.print(F(": "));
  Serial.print(weight, 3);
  Serial.print(F(" kg -> raw reading "));
  Serial.print(raw, 3);
  Serial.println(useLiveRaw ? F(" (live)") : F(" (entered)"));
}

void printPoints()
{
  if (pointCount == 0)
  {
    Serial.println(F("No points recorded yet."));
    return;
  }

  Serial.println(F("Recorded points (#, kg, raw):"));
  for (int i = 0; i < pointCount; i++)
  {
    Serial.print(F("  "));
    Serial.print(i + 1);
    Serial.print(F(": "));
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

  // A line needs at least two different weights; otherwise the slope
  // divides by zero.
  bool weightsDiffer = false;
  for (int i = 1; i < pointCount; i++)
  {
    if (knownWeights[i] != knownWeights[0])
    {
      weightsDiffer = true;
      break;
    }
  }
  if (!weightsDiffer)
  {
    Serial.println(F("All points have the same weight. Record at least 2 different weights."));
    return;
  }

  // Simple linear regression (least squares) forcing a best-fit line:
  // raw = slope * weight + intercept
  // Sums are taken about the means, which keeps 32-bit float rounding small.
  float n = pointCount;
  float sumX = 0, sumY = 0;

  for (int i = 0; i < pointCount; i++)
  {
    sumX += knownWeights[i];
    sumY += rawReadings[i];
  }

  float meanX = sumX / n;
  float meanY = sumY / n;
  float sxx = 0, sxy = 0, syy = 0;

  for (int i = 0; i < pointCount; i++)
  {
    float dx = knownWeights[i] - meanX;
    float dy = rawReadings[i] - meanY;
    sxx += dx * dx;
    sxy += dx * dy;
    syy += dy * dy;
  }

  float slope = sxy / sxx;
  float intercept = meanY - slope * meanX;

  if (slope == 0)
  {
    Serial.println(F("Raw readings don't change with weight. Check the load cell wiring."));
    return;
  }

  float rSquared = (sxy * sxy) / (sxx * syy);

  Serial.println();
  Serial.println(F("=== Calibration Result ==="));
  Serial.print(F("Points used: "));
  Serial.println(pointCount);
  Serial.print(F("Best-fit line: raw = "));
  Serial.print(slope, 4);
  Serial.print(F(" * kg + "));
  Serial.println(intercept, 4);
  Serial.print(F("R^2: "));
  Serial.println(rSquared, 6);
  Serial.println();

  // Error of each point against the line, converted to kg. Positive means
  // the load cell read heavier than the known weight.
  Serial.println(F("Point errors (#, kg, error kg):"));
  float maxAbsError = 0;
  int maxErrorPoint = 1;
  for (int i = 0; i < pointCount; i++)
  {
    float errorKg = (rawReadings[i] - (slope * knownWeights[i] + intercept)) / slope;
    if (fabs(errorKg) > maxAbsError)
    {
      maxAbsError = fabs(errorKg);
      maxErrorPoint = i + 1;
    }

    Serial.print(F("  "));
    Serial.print(i + 1);
    Serial.print(F(": "));
    Serial.print(knownWeights[i], 3);
    Serial.print(F(", "));
    Serial.println(errorKg, 3);
  }
  Serial.print(F("Largest error: point "));
  Serial.print(maxErrorPoint);
  Serial.print(F(", "));
  Serial.print(maxAbsError, 3);
  Serial.println(F(" kg"));
  Serial.println();

  Serial.print(F("Use this in your main code:"));
  Serial.println();
  Serial.print(F("#define calibrationFactor "));
  Serial.println(slope, 4);
  Serial.println();
  if (slope < 0)
  {
    Serial.println(F("WARNING: the factor is negative, so tension would read negative in"));
    Serial.println(F(" the main code's tensile modes. Check the load cell's wiring/orientation."));
    Serial.println();
  }
  Serial.println(F("(intercept should be close to 0 if your tare was clean;"));
  Serial.println(F(" a large intercept suggests re-taring or checking your rig)"));
}
