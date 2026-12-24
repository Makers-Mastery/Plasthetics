/*
  Universal Tensile Testing Machine Code By Xieshi aka CrazyBlackStone
  VERSION 2.1.1 REV 3, owner mod "50mm" v1 (2026-10-16)
  Designed for use with custom PCB
  Project published under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/

  Pair with ATTiny_Code_50mm.ino (8 MHz). I2C packet unchanged: 6 bytes, speed as a big-endian long (steps/s), dir, status.
  HARDWARE: set the J1 microstep jumpers to MS2 only (middle pair, J1 pins 3-4) = 1/4 step on A4988 and DRV8825.

  Change history (owner mods on top of upstream 2.1.1 rev 3):
  - (earlier) calibrationFactor, PLX-DAQ with Millis column, (long) speed macros, 32-bit speed in a 6-byte packet (owner).
  - 2026-10-16 (main session): microStep 16 -> 4 (10,000 steps/mm); fast mode 10 -> 50 mm/min (8,333 steps/s);
    stepsPerMm macro, speeds = stepsPerMm*multiplier/600 (multiply before divide); jogSpeedMultiplier (15 mm/min)
    replaces the fixed 10000 steps/s; mode string and debug print.
  - 2026-10-16 (phase-1 review):
      Mode-5 threshold check now requires testStart. Before, with mode 5 selected it fired whenever millis() passed
      30 s with no test running, so selecting mode 5, jogging, or pressing stop started a FAST tensile move
      (now 50 mm/min). In mode 5, "stop" did not stay stopped.
      Endstop condition parenthesised: (endstop1 || endstop2) && !emergencyStop.
  - 2026-10-25/26 (main session): serial input trim() (works with any Serial Monitor line ending);
    endstopTriggeredLevel option, set HIGH for the HUAREW endstop modules (red-white-black on J2/J3);
    commented 2000 kg calibrationFactor (2193.96) ready to swap in. Verified on the machine at 24 V
    with the 17HS15-1584S-MG100 motor (2026-10-28).
  - 2026-11-01 (main session, pre-Phase-2 test prep; since flashed and used for the shakedown pulls):
      2000 kg calibrationFactor (2193.96) made active. PLX-DAQ logging on, with an Event column.
      Serial 9600 -> 115200 baud, Serial.setTimeout 20 ms (readString() used to stall the loop 1 s per command).
      Logging at the HX711's full rate (80 SPS) whenever the motor moves, instead of a fixed 10 Hz.
      Latched software load stop (loadStopKg): stops the motor, logs LOAD_STOP, then allows only the unloading jog
      until the load falls below loadStopReleaseKg.
      Sync LED on pin 8: on at test time 0 (LED_ON row), off when the test ends (stop reason row) or on E-stop.
      The 10 s blocking delay after a test is replaced by a 10 s OLED hold that doesn't block.
      Endstop already pressed at power-up: that switch is ignored until it has been released for 200 ms, so you
      can jog off it. Tests are refused until then. The other endstop stays active.
      Crosshead displacement: modelled from the commanded speeds (mirroring the ATtiny ramp), logged as
      "Crosshead mm" from test start, and a travelLimitMm stop (TRAVEL_STOP row).
  - 2026-12-24 (public release): loadStopKg set to 150, the conservative starting value. Check your own machine's limits.
  NOTE: modes 2 and 4 (fast tensile/compression) and the mode-5 switch now run at 50 mm/min.
*/

//Need Wire library. It should come preinstalled with Arduino IDE.
#include <Wire.h>

//Need HX711 library https://github.com/bogde/HX711
#include <HX711.h>

//Need U8x8 library, which is included in the u8g2 library https://github.com/olikraus/u8g2
#include <U8x8lib.h>

//----------USER PARAMETERS----------

//PLX-DAQ - Excel data collection. Uncomment this if you have PLX-DAQ set up for data analysis.
//Rows: DATA,TIME,<millis>,<test time ms>,<load kg>,<crosshead mm>,<event>. Event is blank on normal rows; LED_ON marks
//test time 0 (first video frame with the LED lit) and the stop row (STOP_USER, LOAD_STOP, TRAVEL_STOP, ESTOP) marks
//the LED switching off.
#define plxdaq

//Serial speed. Set PLX-DAQ's baud box and the Serial Monitor to the same value.
//9600 baud carries only ~30 DATA rows/s, too few for the HX711's 80 SPS.
#define serialBaud 115200

//Calibration setup: if you know your load cell's calibration factor, uncomment and change the calibration factor below. If you don't want to calibrate the load cell, comment this out.
#define calibration

//#define calibrationFactor 1.9305 * 2280 * 0.09806// this value is obtained by calibrating the scale with known weights, details in https://github.com/bogde/HX711
//#define calibrationFactor 8058  // derived empirically from known-weight testing, not theoretical
//#define calibrationFactor 8378.9257 //calibration code
//#define calibrationFactor 8916.4482 //orange crane scale calibration
//#define calibrationFactor 8679.25 //orange crane scale calibration then adjusted (500 kg cell, now the spare). Use this line only if the 500 kg cell is fitted
#define calibrationFactor 2193.96 //2000 kg cell (installed): pooled rising-load fit of calibration.txt passes 1-3 (2026-10-19)
//increase value to lower kg, decrease value to raise kg
//The factor MUST match the fitted cell: the 500 kg factor on the 2000 kg cell reads about 1/4 of the true load,
//so the load stop below would trip at about 4x its setting.

//Software load stop, in kg, relative to the last tare. Protects the drivetrain, not the load cell:
//gearbox 5 N*m continuous ~220 kg, coupler may slip above ~200 kg, printed parts ~150 kg (Printables v2 author).
//Start at 150 for the first loaded pulls; raise to 200 after checking the printed parts and the coupler. Never above ~220.
//Expect ~1-2 kg of overshoot at 80 SPS (one sample plus the HX711's ~50 ms settling at 50 mm/min).
#define loadStopKg 150
//After a load stop, only the jog that unloads the cell is allowed until |load| falls below this.
#define loadStopReleaseKg (loadStopKg * 0.25)

//Crosshead travel limit for a test, mm (0 = off). Ends the test with a TRAVEL_STOP row. 50 mm = 1 min at 50 mm/min,
//the Phase 1 proposed end criterion. Also protects the rail while its usable stroke is still unmeasured.
#define travelLimitMm 50

//Crosshead model: must match the ATtiny_Code_50mm ramp (RAMP_START_SPS, RAMP_STEP_SPS / RAMP_TICK_US).
#define rampStartSps 400.0
#define rampAccelSps2 25000.0 //100 steps/s every 4 ms

//set this to the basic steps per revolution of your stepper motor (not counting in gear ratio). It is 200 for 1.8 degree stepper motors and 400 for 0.9 degree stepper motors. Leave unchanged if you don't know - in most cases it is 200 steps per rev.
#define stepsPerRev 200
//set this to the microstepping setting. This does not control the microstepping of the driver - it simply sets the step rate. Set the microstepping mode in hardware through the MS pins.
//1/4 step = MS2 jumper only (MS1 and MS3 open) on both A4988 and DRV8825. 1/16 needed 33,333 steps/s for 50mm/min, which the ATTiny can't generate.
#define microStep 4
//set this to the gear ratio of the stepper motor you're using
#define gearRatio 100
//set this to the lead screw lead you're using
#define leadScrewPitch 8
//don't change this unless you want to change the modulus start speed
#define modulusSpeedMultiplier 25
//don't change this unless you want to change the slow speed
#define slowSpeedMultiplier 50
//don't change this unless you want to change the fast speed. 500 = 50mm/min (ASTM D638 Speed B / nonrigid Type III speed)
#define fastSpeedMultiplier 500 //50mm/min. 300 (30mm/min) was the 12 V no-load limit test on 2026-10-25
//jog speed for the up/down buttons. 150 = 15mm/min, the same as the old fixed 10000 steps/s at 1/16 microstepping
#define jogSpeedMultiplier 150
//modulus test threshold. Used to determine when to change speed to fast.
#define modulusThreshold 30000
//reading attempts to be taken on each reading; the average of the attempts will be displayed.
//Upstream advice was 8 at 80 SPS, but averaging 8 throws the 80 SPS away (back to 10 readings/s).
//Keep 1: every conversion is logged, and smoothing, if needed, is done afterwards in the analysis.
#define readAttempts 1
//endstop signal level that means "triggered". LOW = plain normally-open switch between signal and GND (upstream default).
//HIGH = 3D-printer style endstop modules that hold the signal LOW when released and drive it HIGH when pressed.
//With HIGH, an unplugged endstop header reads HIGH (internal pull-up) and triggers the E-stop, so both endstops must be connected.
#define endstopTriggeredLevel HIGH //HUAREW endstop modules on J2/J3 (2026-10-26): red (NO) to +5V pin 1, white (COM/signal) to pin 2, black (NC) to GND pin 3.
//Released = LOW, pressed = HIGH (driven by red), unplugged = HIGH (pull-up). Red must be connected: the module's LED path pulls a floating signal low.

//pin definitions
#define EStopPin 2
#define tarePin 3
#define moveUpPin 4
#define modePin 5
#define startPin 6
#define moveDownPin 7
#define ledPin 8
#define endStop1Pin 9
#define endStop2Pin 10
#define enablePin 13
#define DTPin A0
#define SCKPin A1
#define dCalDTPin A2
#define dCalSCKPin A3

//parameters
bool testStart = false;
bool moveStepper = false;
byte stepperDir = 0;
byte stepperStatus = 0; //0 = stopped, 1 = moving
int multiplier = 1;
//speeds in steps/s. Multipliers are tenths of mm/min, so steps/s = steps/mm * multiplier / 600.
//Multiply before dividing: the old "/ 60 * multiplier" truncated 666.67 to 666 steps/mm/min (166.67 to 166 at 1/4 step, 0.4% slow).
#define stepsPerMm ((long)stepsPerRev * microStep * gearRatio / leadScrewPitch)
#define modulusSpeed (stepsPerMm * modulusSpeedMultiplier / 600)
#define slowSpeed (stepsPerMm * slowSpeedMultiplier / 600)
//#define fastSpeed stepsPerRev * microStep * gearRatio / leadScrewPitch / 60 * fastSpeedMultiplier
#define fastSpeed (stepsPerMm * fastSpeedMultiplier / 600)
#define jogSpeed (stepsPerMm * jogSpeedMultiplier / 600)
//int stepperSpeed = slowSpeed;
long stepperSpeed = slowSpeed;
byte stepperSpeedHigh;
byte stepperSpeedLow;
//While the motor moves (test or jog), every HX711 conversion is read (80 SPS on the red module).
//While it is stopped, readings are taken every idleMeasurementDelay for the OLED/serial readout.
#define idleMeasurementDelay 800000UL //us
#define displayHoldTime 10000UL //ms the OLED keeps the result after a test (replaces the old blocking delay(10000))
float measurementMax = 0;
float lastLoad = 0; //last reading, kg, with the test's sign multiplier applied
unsigned long lastMeasurement = 0;
unsigned long lastDisplay = 0;
unsigned long displayHoldUntil = 0;
bool loadStopLatched = false;
int loadStopSign = 0; //+1 tripped in tension (unload = dir 1), -1 tripped in compression (unload = dir 0)
bool endstopOverride1 = false; //true = endstop was pressed at power-up and is ignored until released
bool endstopOverride2 = false;
unsigned long endstop1ReleasedSince = 0;
unsigned long endstop2ReleasedSince = 0;
#define endstopReleaseTime 200UL //ms an overridden endstop must read released before protection returns (debounce)

//Crosshead position model (steps, + = dir 0 = tensile pull). The Nano doesn't see the step pulses, so it integrates
//the commanded speed profile segment by segment, mirroring the ATtiny's ramp. Open loop: skipped steps aren't seen.
float segX0 = 0;          //position at the start of the current segment, steps
float segV0 = 0;          //speed at the segment start, steps/s
float segVt = 0;          //target speed, steps/s
int segSign = 0;          //+1 dir 0, -1 dir 1, 0 stopped
unsigned long segT0 = 0;  //micros() at the segment start
float testStartX = 0;     //position at test start, steps
unsigned long testStartTime = 0;
unsigned long testTime = 0;
byte mode = 1; //1 - tensile slow, 2 - tensile fast, 3 - compression slow, 4 - compression fast, 5 - modulus
bool modeOldState = HIGH;
bool startOldState = HIGH;
bool tareOldState = HIGH;
bool moveUpOldState = HIGH;
bool moveDownOldState = HIGH;
bool confirmMode = false;
bool emergencyStop = false;
String stringMode;

U8X8_SSD1306_128X64_NONAME_HW_I2C u8x8(/* reset=*/ U8X8_PIN_NONE);
HX711 scale;

void setup() {
  Serial.begin(serialBaud);
  Serial.setTimeout(20); //readString() returns 20 ms after the last character instead of the default 1000 ms
  Wire.begin();
#ifndef plxdaq
  Serial.println(F("INITIALIZING"));
  Serial.print(F("stepsPerMm = "));
  Serial.println(stepsPerMm);
  Serial.print(F("fastSpeed = "));
  Serial.println(fastSpeed);
  Serial.print(F("slowSpeed = "));
  Serial.println(slowSpeed);
#endif

  u8x8.begin();
  u8x8.setPowerSave(0);
  u8x8.setFont(u8x8_font_inr21_2x4_r);

  u8x8.setCursor(0, 0);

  scale.begin(DTPin, SCKPin);

#ifdef calibration
  scale.set_scale(calibrationFactor);
#endif

  scale.tare(20);

  pinMode(moveUpPin, INPUT);
  digitalWrite(moveUpPin, HIGH);

  pinMode(moveDownPin, INPUT);
  digitalWrite(moveDownPin, HIGH);

  pinMode(modePin, INPUT);
  digitalWrite(modePin, HIGH);

  pinMode(startPin, INPUT);
  digitalWrite(startPin, HIGH);

  pinMode(tarePin, INPUT);
  digitalWrite(tarePin, HIGH);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  pinMode(EStopPin, INPUT);
  digitalWrite(EStopPin, HIGH);

  pinMode(enablePin, OUTPUT);
  digitalWrite(enablePin, LOW);

  pinMode(endStop1Pin, INPUT);
  digitalWrite(endStop1Pin, HIGH);

  pinMode(endStop2Pin, INPUT);
  digitalWrite(endStop2Pin, HIGH);

  //An endstop already pressed at power-up (e.g. after an endstop E-stop and reset) would E-stop again at once,
  //so you could never jog off it. Ignore that switch until it releases; tests are refused meanwhile.
  //An unplugged endstop reads "pressed" and never releases, so tests stay blocked - plug it in.
  delay(5);
  endstopOverride1 = (digitalRead(endStop1Pin) == endstopTriggeredLevel);
  endstopOverride2 = (digitalRead(endStop2Pin) == endstopTriggeredLevel);

  attachInterrupt(digitalPinToInterrupt(EStopPin), stopNow, FALLING);

#ifndef plxdaq
  Serial.println(F("INITIALIZATION COMPLETE"));
#else
  Serial.println(F("CLEARDATA"));
  //Serial.println(F("LABEL,Time,Test Time,Value"));
  Serial.println(F("LABEL,Time,Millis,Test Time,Value,Crosshead mm,Event"));
#endif
  if (endstopOverride1 || endstopOverride2)
  {
    Serial.println(F("Endstop pressed at power-up: jog slowly AWAY from it (press Start to stop a jog). Tests are blocked until it releases."));
  }
}

void loop() {

  //EMERGENCY STOP
  bool endstop1Pressed = (digitalRead(endStop1Pin) == endstopTriggeredLevel);
  bool endstop2Pressed = (digitalRead(endStop2Pin) == endstopTriggeredLevel);
  if (endstopOverride1)
  {
    if (endstop1Pressed) endstop1ReleasedSince = 0;
    else if (endstop1ReleasedSince == 0) endstop1ReleasedSince = millis() | 1;
    else if (millis() - endstop1ReleasedSince >= endstopReleaseTime)
    {
      endstopOverride1 = false;
      Serial.println(F("Endstop 1 released - endstop protection restored"));
    }
  }
  if (endstopOverride2)
  {
    if (endstop2Pressed) endstop2ReleasedSince = 0;
    else if (endstop2ReleasedSince == 0) endstop2ReleasedSince = millis() | 1;
    else if (millis() - endstop2ReleasedSince >= endstopReleaseTime)
    {
      endstopOverride2 = false;
      Serial.println(F("Endstop 2 released - endstop protection restored"));
    }
  }
  if (((endstop1Pressed && !endstopOverride1) || (endstop2Pressed && !endstopOverride2)) && !emergencyStop)
  {
    stopNow();
    Serial.println(F("Endstop triggered - emergency stop"));
  }

  if (emergencyStop)
  {
    if (testStart)
    {
      logEvent(F("ESTOP")); //LED already switched off in stopNow()
    }
    stepperSpeed = 0;
    stepperDir = 0;
    stepperStatus = 0;
    sendCommand();

    Serial.println(F("\n\n\n-EMERGENCY STOP - RESET TO CLEAR-\n-EMERGENCY STOP - RESET TO CLEAR-\n-EMERGENCY STOP - RESET TO CLEAR-"));
    u8x8.clear();
    u8x8.print(F("E-STOP\nRESET"));
    for (;;);
  }

  String inputString;
  bool serialAvailable = false;
  while (Serial.available())
  {
    serialAvailable = true;
    inputString = Serial.readString();
    inputString.trim(); //strip the \r\n the Serial Monitor adds unless set to "No line ending" (2026-10-25)
    inputString.toLowerCase();
  }
  if (serialAvailable)
  {
    if (inputString == "start")
    {
      checkMode();
      Serial.println("Current mode is: " + stringMode + ". Confirm? Y/N");
      confirmMode = true;
    }
    else if (inputString == "stop")
    {
      stopTest();
    }
    else if (inputString == "tare")
    {
      tareScale();
    }
    else if (inputString == "up")
    {
      moveUp();
    }
    else if (inputString == "down")
    {
      moveDown();
    }
    else if (inputString == "mode")
    {
      changeMode();
    }
    else if (inputString == "y" && confirmMode)
    {
      startTest();
    }
    else if (inputString == "n" && confirmMode)
    {
      confirmMode = false;
      Serial.println(F("\n-TEST CANCELLED-\n"));
    }
    else
    {
      Serial.println(F("Unknown Command"));
    }
  }

  bool modeNewState = digitalRead(modePin);
  bool moveUpNewState = digitalRead(moveUpPin);
  bool moveDownNewState = digitalRead(moveDownPin);
  bool startNewState = digitalRead(startPin);
  bool tareNewState = digitalRead(tarePin);

  if (!digitalRead(moveUpPin) && moveUpNewState != moveUpOldState && moveUpNewState == LOW)
  {
    moveUp();
  }
  else if (!digitalRead(moveDownPin) && moveDownNewState != moveDownOldState && moveDownNewState == LOW)
  {
    moveDown();
  }
  else if (!digitalRead(modePin) && modeNewState != modeOldState && modeNewState == LOW && !testStart)
  {
    changeMode();
    delay(10);
  }
  else if (!digitalRead(startPin) && startNewState != startOldState && startNewState == LOW)
  {
    if (!testStart && !moveStepper)
    {
      startTest();
    }
    else
    {
      stopTest();
    }
    delay(10);
  }
  else if (!digitalRead(tarePin) && tareNewState != tareOldState && tareNewState == LOW)
  {
    tareScale();
    delay(10);
  }

  modeOldState = modeNewState;
  startOldState = startNewState;
  moveUpOldState = moveUpNewState;
  moveDownOldState = moveDownNewState;
  tareOldState = tareNewState;

  testTime = millis() - testStartTime;

  //Read every new HX711 conversion while the motor moves (80 SPS), otherwise every idleMeasurementDelay.
  //is_ready() means get_units(1) returns at once instead of blocking the loop for up to one conversion.
  bool motorMoving = moveStepper || testStart;
  if (scale.is_ready() && (motorMoving || (micros() - lastMeasurement) >= idleMeasurementDelay))
  {
    lastMeasurement = micros();
    float rawLoad = scale.get_units(readAttempts); //kg since the last tare: + tension, - compression
    float measurement = rawLoad * multiplier;
    lastLoad = measurement;

    if (testStart)
    {
      if (measurement >= measurementMax)
      {
        measurementMax = measurement;
      }
      float crossMm = crossheadMm();
#ifdef plxdaq
      logRow(measurement, crossMm, NULL); //logged before the stop checks, so the tripping reading is kept
#else
      Serial.print(measurement);
      Serial.print(',');
      Serial.println(crossMm, 3);
#endif
      if (travelLimitMm > 0 && crossMm >= travelLimitMm)
      {
        endTest(F("TRAVEL_STOP"));
      }
    }
    else
    {
#ifndef plxdaq
      Serial.println(measurement);
#endif
      //OLED refresh is slow (I2C), so limit it to the idle rate and leave the post-test result up for displayHoldTime
      if ((long)(millis() - displayHoldUntil) >= 0 && (millis() - lastDisplay) >= idleMeasurementDelay / 1000)
      {
        lastDisplay = millis();
        String modeStr = String(mode);
        u8x8.clear();
        u8x8.println(String(measurement) + "\nMode: " + modeStr);
      }
    }

    checkLoadStop(rawLoad);
  }

  //testStart guard (2026-10-16): without it this fired when no test was running (see header)
  if (testStart && mode == 5 && testTime >= modulusThreshold && stepperSpeed != fastSpeed)
  {
    Serial.println(F("THRESHOLD REACHED"));
    stepperSpeed = fastSpeed;
    stepperDir = 0;
    multiplier = 1;
    stepperStatus = 1;
    sendCommand();
  }
}


void startTest()
{
  confirmMode = false;
  if (loadStopLatched)
  {
    Serial.println(F("Start refused: load stop latched. Jog to unload first."));
    return;
  }
  if (endstopOverride1 || endstopOverride2)
  {
    Serial.println(F("Start refused: an endstop is still pressed (or unplugged) since power-up. Jog off it first."));
    return;
  }
  moveStepper = true;
  //digitalWrite(enablePin, LOW);

  Serial.println(F("\n-TEST START-\n"));

  scale.tare(20);
  if (mode == 1)
  {
    stepperSpeed = slowSpeed;
    stepperDir = 0;
    multiplier = 1;
  }
  else if (mode == 2)
  {
    stepperSpeed = fastSpeed;
    stepperDir = 0;
    multiplier = 1;
  }
  else if (mode == 3)
  {
    stepperSpeed = slowSpeed;
    stepperDir = 1;
    multiplier = -1;
  }
  else if (mode == 4)
  {
    stepperSpeed = fastSpeed;
    stepperDir = 1;
    multiplier = -1;
  }
  else if (mode == 5)
  {
    stepperSpeed = modulusSpeed;
    stepperDir = 0;
    multiplier = 1;
  }

  stepperStatus = 1;

  testStart = true;
  measurementMax = 0;
  lastLoad = 0;

  u8x8.clear();
  u8x8.println("Test\nStarted");

  //Sync mark: the LED comes on at test time 0, so the first video frame with it lit = the LED_ON row.
  testStartTime = millis();
  testTime = 0;
  testStartX = crossheadSteps(micros()); //crosshead logged relative to here

  digitalWrite(ledPin, HIGH);
  logEvent(F("LED_ON"));

  sendCommand(); //motor starts ~1 ms after the LED, then ramps for ~0.33 s
}

void stopTest()
{
  endTest(F("STOP_USER"));
}

//Stops the motor and, if a test is running, switches the LED off (second sync mark) and logs why it ended.
void endTest(const __FlashStringHelper* reason)
{
  Serial.println(F("\n-STOP-\n"));

  stepperSpeed = 0;
  stepperDir = 0;
  stepperStatus = 0;
  sendCommand();

  moveStepper = false;
  //digitalWrite(enablePin, HIGH);

  digitalWrite(ledPin, LOW);
  if (testStart)
  {
    logEvent(reason);
    testStart = false;
    u8x8.clear();
    String measMaxStr = String(measurementMax);
    u8x8.println("Max: \n" + measMaxStr);
#ifndef plxdaq
    String testTimeStr = String(millis() - testStartTime);
    Serial.println("Time: " + testTimeStr + "\nMaximum value: " + measMaxStr);
#endif
    //Was delay(10000), which ignored buttons, serial and endstops for 10 s. Now only the OLED waits.
    displayHoldUntil = millis() + displayHoldTime;
  }
}

//Latched software load stop. rawLoad is kg since the last tare, before the mode's sign multiplier.
void checkLoadStop(float rawLoad)
{
  if (!loadStopLatched && fabs(rawLoad) >= loadStopKg)
  {
    loadStopLatched = true;
    loadStopSign = (rawLoad > 0) ? 1 : -1;
    endTest(F("LOAD_STOP")); //stops the motor whether or not a test is running
    Serial.print(F("\n-LOAD STOP- "));
    Serial.print(rawLoad);
    Serial.println(F(" kg. Only the unloading jog is allowed until the load drops below the release level."));
    u8x8.clear();
    u8x8.println("LOAD STOP\n" + String(rawLoad));
    displayHoldUntil = millis() + displayHoldTime;
  }
  else if (loadStopLatched && fabs(rawLoad) < loadStopReleaseKg)
  {
    loadStopLatched = false;
    Serial.println(F("Load stop cleared"));
  }
}

//true (and a message) if this jog direction is blocked by a latched load stop.
//dir 0 = tensile pull (Up), dir 1 = compression direction (Down).
bool jogBlocked(byte dir)
{
  if (!loadStopLatched)
  {
    return false;
  }
  byte unloadDir = (loadStopSign > 0) ? 1 : 0;
  if (dir == unloadDir)
  {
    return false;
  }
  Serial.println(F("Jog refused: load stop latched. Only the unloading direction is allowed."));
  return true;
}

//One log row stamped with millis() and test time. event = NULL for a plain data row.
void logRow(float value, float crossMm, const __FlashStringHelper* event)
{
  unsigned long now = millis();
  Serial.print(F("DATA,TIME,"));
  Serial.print(now);
  Serial.print(',');
  Serial.print(now - testStartTime);
  Serial.print(',');
  Serial.print(value);
  Serial.print(',');
  Serial.print(crossMm, 3);
  Serial.print(',');
  if (event != NULL)
  {
    Serial.print(event);
  }
  Serial.println();
}

void logEvent(const __FlashStringHelper* event)
{
#ifdef plxdaq
  logRow(lastLoad, crossheadMm(), event);
#else
  Serial.print(F("EVENT,"));
  Serial.print(millis());
  Serial.print(',');
  Serial.print(millis() - testStartTime);
  Serial.print(',');
  Serial.print(crossheadMm(), 3);
  Serial.print(',');
  Serial.println(event);
#endif
}

//----------Crosshead model----------
//Distance (steps) covered t seconds into the current segment: linear ramp from segV0 to segVt, then constant.
float segDistance(float t)
{
  if (segV0 >= segVt)
  {
    return segVt * t;
  }
  float tRamp = (segVt - segV0) / rampAccelSps2;
  if (t < tRamp)
  {
    return segV0 * t + 0.5 * rampAccelSps2 * t * t;
  }
  return segV0 * tRamp + 0.5 * rampAccelSps2 * tRamp * tRamp + segVt * (t - tRamp);
}

float segSpeed(float t)
{
  if (segSign == 0)
  {
    return 0;
  }
  float v = segV0 + rampAccelSps2 * t;
  return (v < segVt) ? v : segVt;
}

//Modelled crosshead position at micros() = now, steps (+ = dir 0).
float crossheadSteps(unsigned long now)
{
  if (segSign == 0)
  {
    return segX0;
  }
  return segX0 + segSign * segDistance((now - segT0) * 1e-6);
}

//Crosshead travel since test start, mm, positive in the test's direction (the same sign convention as the load).
float crossheadMm()
{
  return (crossheadSteps(micros()) - testStartX) / stepsPerMm * multiplier;
}

//Called after every command the ATtiny accepts. Mirrors ATTiny_Code_50mm: fresh start or reversal ramps from
//RAMP_START_SPS, speeding up mid-move ramps from the current speed, slowing down or stopping is immediate.
void updateCrossheadModel()
{
  unsigned long now = micros();
  float t = (now - segT0) * 1e-6;
  float x = crossheadSteps(now);
  float vNow = segSpeed(t);
  int newSign = (stepperStatus == 1 && stepperSpeed > 0) ? ((stepperDir == 0) ? 1 : -1) : 0;
  float target = stepperSpeed;

  segX0 = x;
  segT0 = now;
  if (newSign == 0)
  {
    segSign = 0;
    segV0 = 0;
    segVt = 0;
    return;
  }
  if (segSign == 0 || newSign != segSign || vNow <= 0)
  {
    segV0 = (target < rampStartSps) ? target : rampStartSps;
  }
  else if (target < vNow)
  {
    segV0 = target;
  }
  else
  {
    segV0 = vNow;
  }
  segVt = target;
  segSign = newSign;
}

void tareScale()
{
  Serial.println(F("\n-SCALE TARE-\n"));
  scale.tare(20);
}

void moveUp()
{
  if (jogBlocked(0))
  {
    return;
  }
  moveStepper = true;
  //digitalWrite(enablePin, LOW);
  Serial.println(F("\n-MOVING UP-\n"));

  //stepperSpeed = fastSpeed;
  stepperSpeed = jogSpeed;
  stepperDir = 0;
  stepperStatus = 1;
  sendCommand();
}

void moveDown()
{
  if (jogBlocked(1))
  {
    return;
  }
  moveStepper = true;
  //digitalWrite(enablePin, LOW);
  Serial.println(F("\n-MOVING DOWN-\n"));

  //stepperSpeed = fastSpeed;
  stepperSpeed = jogSpeed;
  stepperDir = 1;
  stepperStatus = 1;
  sendCommand();
}

void changeMode()
{
  if (mode < 5)
  {
    mode++;
  }
  else
  {
    mode = 1;
  }
  checkMode();
  Serial.println("CURRENT MODE: " + stringMode);
}

void checkMode()
{
  if (mode == 1)
  {
    stringMode = F("SLOW Tensile Test");
  }
  else if (mode == 2)
  {
    stringMode = F("FAST Tensile Test (50mm/min)");
  }
  else if (mode == 3)
  {
    stringMode = F("SLOW Compression Test");
  }
  else if (mode == 4)
  {
    stringMode = F("FAST Compression Test");
  }
  else if (mode == 5)
  {
    stringMode = F("Tensile Modulus Test");
  }
}

void stopNow()
{
  digitalWrite(enablePin, HIGH);
  digitalWrite(ledPin, LOW); //sync LED off on any E-stop (button, endstop or I2C failure)
  //pinMode(EStopPin, OUTPUT);
  //digitalWrite(EStopPin, LOW);

  moveStepper = false;
  emergencyStop = true;
}

void sendCommand()
{
  /*stepperSpeedHigh = *((uint8_t*)&(stepperSpeed)+1);
    stepperSpeedLow = *((uint8_t*)&(stepperSpeed)+0);
    byte sendInfo[4] = {stepperSpeedHigh, stepperSpeedLow, stepperDir, stepperStatus};
    Wire.beginTransmission(9);
    for (int i=0; i<4; i++)
    {
    Wire.write(sendInfo[i]);  //data bytes are queued in local buffer
    }
    byte sendStatus = Wire.endTransmission();
  */
  byte sendInfo[6];
  sendInfo[0] = *((uint8_t*) & (stepperSpeed) + 3);
  sendInfo[1] = *((uint8_t*) & (stepperSpeed) + 2);
  sendInfo[2] = *((uint8_t*) & (stepperSpeed) + 1);
  sendInfo[3] = *((uint8_t*) & (stepperSpeed) + 0);
  sendInfo[4] = stepperDir;
  sendInfo[5] = stepperStatus;
  Wire.beginTransmission(9);
  for (int i = 0; i < 6; i++) {
    Wire.write(sendInfo[i]);
  }
  byte sendStatus = Wire.endTransmission();
  if (sendStatus != 0)
  {
    String sendStatusStr = String(sendStatus);
    Serial.println("Send failed (" + sendStatusStr + ")- emergency stop");
    stopNow();
  }
  else
  {
    updateCrossheadModel();
  }
}
