/*
  Universal Tensile Testing Machine ATTiny85 Code By Xieshi aka CrazyBlackStone
  VERSION 2.1.1 REV 2, owner mod "50mm" v1 (2026-10-16)
  Designed for use with custom PCB
  Project published under CC-BY-NC-SA license https://creativecommons.org/licenses/by-nc-sa/4.0/
  Code published under GNU General Public V3 https://www.gnu.org/licenses/gpl-3.0.en.html

  Pair with Main_Code_50mm.ino on the Nano. I2C packet (unchanged, 6 bytes):
    [speed MSB, speed, speed, speed LSB (long, steps/s, big-endian), dir (0/1), status (0 stop / 1 move)]

  REQUIRES the ATtiny85 clocked at 8 MHz internal (Tools > Clock > 8 MHz internal,
  then Tools > Burn Bootloader to set the fuses). At 1 MHz the loop cannot keep up with
  8,333 steps/s and the compile stops with an #error below.

  Change history (owner mods on top of upstream 2.1.1 rev 2):
  - (earlier) 32-bit speed in a 6-byte packet, no divide-by-10 (owner).
  - 2026-10-16 (main session): integer step interval computed once per I2C command instead of
    a float divide every loop pass; lastStep += stepInterval scheduling; lastStep resync when a
    move starts; direct PORTB step pulse (2 us); stepperSpeed > 0 guard.
  - 2026-10-16 (phase-1 review):
      Acceleration ramp. The motor (17HS13-0404S, 28.5 mH) cannot start instantly at
      2,083 full steps/s (50 mm/min); without a ramp it stalls and just buzzes. The ramp starts
      at RAMP_START_SPS and adds RAMP_STEP_SPS every RAMP_TICK_US (about 0.3 s to 8,333 steps/s).
      Slowing down (and stopping) is immediate, as before.
      Resync the step schedule on EVERY received command, not only when a move starts. Before
      this, the mode-5 switch from 417 to 8,333 steps/s (or any speed change while moving)
      released a burst of up to ~20 catch-up steps at loop speed.
      Catch-up is capped at one step: if the loop falls more than one interval behind (I2C
      receive blocks for ~0.6 ms, USI interrupts), the schedule resyncs instead of bursting.
*/

//Need TinyWireS library https://github.com/rambo/TinyWire
#include <TinyWireS.h>

#if defined(F_CPU) && (F_CPU < 8000000L)
#error "Set Tools > Clock to 8 MHz internal and Burn Bootloader. 1 MHz is too slow for 50 mm/min."
#endif

//pin definitions
const int stepPin = PB3;
const int dirPin = PB4;

//ramp parameters, in steps/s at the driver's microstep setting (written for 1/4 step).
//If you change microstepping, scale RAMP_START_SPS and RAMP_STEP_SPS by the same factor.
#define RAMP_START_SPS 400UL   //100 full steps/s: a safe start-stop rate for this motor
#define RAMP_STEP_SPS 100UL    //added every tick
#define RAMP_TICK_US 4000UL    //4 ms tick -> 25,000 steps/s^2 (0 -> 50 mm/min in ~0.33 s, ~0.14 mm of travel)

//parameters
bool moveStepper;
unsigned long lastStep = 0;
unsigned long lastRamp = 0;
long stepperSpeed = 1000;      //target speed from the Nano, steps/s
unsigned long currentSpeed = 0; //speed being generated now (ramps up to stepperSpeed), steps/s
unsigned long stepInterval = 1000; //microseconds between steps for currentSpeed
long dataArray[6];

void setup() {
  TinyWireS.begin(9);
  pinMode(stepPin, OUTPUT);
  digitalWrite(stepPin, LOW);
  pinMode(dirPin, OUTPUT);
  digitalWrite(dirPin, LOW);
}

void setCurrentSpeed(unsigned long sps) {
  currentSpeed = sps;
  stepInterval = 1000000UL / currentSpeed; //32-bit divide (~50-80 us at 8 MHz), only on a command or a ramp tick
}

void loop() {
  while (TinyWireS.available())
  {
    for (int i = 0; i < 6; i++) {
      dataArray[i] = TinyWireS.receive(); //blocks until each byte arrives
    }
    stepperSpeed = ((long)dataArray[0] << 24) + ((long)dataArray[1] << 16) + ((long)dataArray[2] << 8) + dataArray[3];
    bool wasMoving = moveStepper;
    byte oldDir = (PORTB >> dirPin) & 1;
    if (dataArray[4] == 0) {
      digitalWrite(dirPin, LOW);
    }
    else if (dataArray[4] == 1) {
      digitalWrite(dirPin, HIGH);
    }
    if (dataArray[5] == 0) {
      moveStepper = false;
    }
    else if (dataArray[5] == 1) {
      moveStepper = true;
    }
    if (moveStepper && stepperSpeed > 0) {
      unsigned long target = (unsigned long)stepperSpeed;
      //ramp from RAMP_START_SPS on a fresh start or a reversal; keep the current speed when speeding up mid-move
      if (!wasMoving || oldDir != ((PORTB >> dirPin) & 1) || currentSpeed == 0) {
        setCurrentSpeed(target < RAMP_START_SPS ? target : RAMP_START_SPS);
      }
      else if (target < currentSpeed) {
        setCurrentSpeed(target); //slowing down: immediate
      }
      //restart the schedule on every command so no catch-up burst follows the blocking receive or a speed change
      lastStep = micros();
      lastRamp = lastStep;
    }
    else {
      currentSpeed = 0;
    }
  }

  if (moveStepper && currentSpeed > 0)
  {
    unsigned long now = micros();
    if ((now - lastStep) >= stepInterval)
    {
      //direct port write: digitalWrite() takes several us on the ATTiny
      PORTB |= (1 << stepPin);
      delayMicroseconds(2); //A4988 needs 1us high, DRV8825 1.9us
      PORTB &= ~(1 << stepPin);
      //advance from the scheduled time, not from micros(), so jitter averages out instead of always running slow
      lastStep += stepInterval;
      //but never owe more than one step: if we fell further behind, resync instead of bursting
      if ((now - lastStep) >= stepInterval) {
        lastStep = now;
      }
    }
    //acceleration ramp toward the target speed
    if (currentSpeed < (unsigned long)stepperSpeed && (now - lastRamp) >= RAMP_TICK_US) {
      lastRamp += RAMP_TICK_US;
      unsigned long next = currentSpeed + RAMP_STEP_SPS;
      if (next > (unsigned long)stepperSpeed) {
        next = (unsigned long)stepperSpeed;
      }
      setCurrentSpeed(next);
    }
  }
  TinyWireS_stop_check();
}
