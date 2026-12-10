/*
 * spatel_motor.cpp
 *
 * Spatelmotor. Omhoog = runForward() = positie loopt op.
 * Vanaf eender welke stand eerst omhoog tot de eindschakelaar. Daarna gaat
 * hij altijd een vaste afstand omlaag (SPATEL_STAPPEN_OMLAAG) tot op de
 * kookplaat; het laatste stuk extra traag.
 *
 * Twee manieren van gebruik:
 *  - start(): de volledige testbeweging (TEST_ALLEEN_SPATEL)
 *  - naarBoven(), zakNaarPlaat(), optillen(): losse opdrachten voor de
 *    bandcyclus; na elke opdracht staat de spatel in KLAAR (isKlaar()).
 */
#include "spatel_motor.h"

#include "config.h"
#include "safety.h"
#include "servo_motor.h"

namespace {

enum class Fase : uint8_t {
  UIT, OMHOOG, WACHT_BOVEN, OMLAAG, WACHT_ONDER, KORT_OMHOOG, KLAAR, FOUT
};

FastAccelStepper *motor = nullptr;
Fase fase = Fase::UIT;
uint32_t sinds = 0;
int32_t stappenOmhoog = 0;  // gemeten bij het omhoog draaien (alleen ter info)
bool landen = false;        // laatste stuk omlaag al op lage snelheid gezet
bool losseOpdracht = false; // true: na de opdracht naar KLAAR (bandcyclus)
bool flipNaOptillen = true; // false: na het optillen niet flippen (ophalen)

// Stappen die de spatel in SPATEL_LANDEN_MS aan de landingssnelheid aflegt
constexpr int32_t LANDEN_STAPPEN =
    (int32_t)(SPATEL_SNELHEID_LANDEN_HZ * SPATEL_LANDEN_MS / 1000UL);

// Aantal stappen zodat een beweging 'ms' duurt (trapezium: v * (T - v/a))
int32_t stappenVoor(uint32_t ms) {
  float t = ms / 1000.0f;
  float rampTijd = (float)SPATEL_SNELHEID_HZ / SPATEL_VERSNELLING;
  return lroundf(SPATEL_SNELHEID_HZ * (t - rampTijd));
}

void fout(const char *reden) {
  motor->forceStop();
  fase = Fase::FOUT;
  Serial.printf("!! Spatel gestopt: %s\n", reden);
}

void beweeg(int32_t stappen, Fase volgende, uint32_t snelheidHz) {
  motor->setSpeedInHz(snelheidHz);
  if (motor->move(stappen) != MOVE_OK) {
    fout("move mislukt");
    return;
  }
  fase = volgende;
  sinds = millis();
}

// Omhoog tot de eindschakelaar, vanaf eender welke stand
void startOmhoog() {
  motor->setCurrentPosition(0);
  motor->setSpeedInHz(SPATEL_SNELHEID_HZ);  // omhoog aan volle snelheid
  sinds = millis();
  if (Safety::spatelGeraakt()) {
    stappenOmhoog = 0;
    fase = losseOpdracht ? Fase::KLAAR : Fase::WACHT_BOVEN;
    Serial.println(F("Spatel: eindschakelaar al ingedrukt (0 stappen omhoog)"));
    return;
  }
  Serial.println(F("Spatel: omhoog naar de eindschakelaar..."));
  motor->runForward();
  fase = Fase::OMHOOG;
}

// Vaste afstand omlaag tot op de kookplaat, laatste stuk extra traag
void startOmlaag() {
  Serial.printf("Spatel: omlaag (%ld stappen)\n", (long)SPATEL_STAPPEN_OMLAAG);
  landen = false;
  beweeg(-SPATEL_STAPPEN_OMLAAG, Fase::OMLAAG, SPATEL_SNELHEID_TRAAG_HZ);
}

}  // namespace

namespace SpatelMotor {

bool begin(FastAccelStepperEngine &engine) {
  motor = engine.stepperConnectToPin(PIN_STEP_M4);
  if (motor == nullptr) return false;
  // runForward() = omhoog (naar de eindschakelaar)
  motor->setDirectionPin(PIN_DIR_M4, SPATEL_OMHOOG_DIR_HOOG);
  motor->setSpeedInHz(SPATEL_SNELHEID_HZ);
  motor->setAcceleration(SPATEL_VERSNELLING);
  // EN is gedeeld en wordt door Safety beheerd: bewust geen setEnablePin().
  return true;
}

void start() {
  if (motor == nullptr) return;
  // Volledige testbeweging. Servo beweegt pas aan het einde naar 180 graden.
  losseOpdracht = false;
  flipNaOptillen = true;
  startOmhoog();
}

void naarBoven() {
  if (motor == nullptr) return;
  losseOpdracht = true;
  startOmhoog();
}

void zakNaarPlaat() {
  if (motor == nullptr) return;
  losseOpdracht = true;
  startOmlaag();
}

void optillen(int32_t stappen) {
  if (motor == nullptr) return;
  losseOpdracht = true;
  flipNaOptillen = true;
  Serial.printf("Spatel: %ld stappen omhoog\n", (long)stappen);
  beweeg(stappen, Fase::KORT_OMHOOG, SPATEL_SNELHEID_TRAAG_HZ);
}

void optillenZonderFlip(int32_t stappen) {
  if (motor == nullptr) return;
  losseOpdracht = true;
  flipNaOptillen = false;
  Serial.printf("Spatel: %ld stappen omhoog (zonder flip)\n", (long)stappen);
  beweeg(stappen, Fase::KORT_OMHOOG, SPATEL_SNELHEID_TRAAG_HZ);
}

bool isKlaar() { return fase == Fase::KLAAR; }

bool isFout() { return fase == Fase::FOUT; }

void stop() {
  if (motor == nullptr) return;
  motor->forceStop();
  fase = Fase::UIT;
}

void update() {
  if (motor == nullptr) return;
  if (fase == Fase::UIT || fase == Fase::KLAAR || fase == Fase::FOUT) return;

  if (Safety::vergrendeld()) {
    fout("noodstop");
    return;
  }

  uint32_t verstreken = millis() - sinds;
  switch (fase) {
    case Fase::OMHOOG:
      if (Safety::spatelGeraakt()) {
        motor->forceStop();
        stappenOmhoog = motor->getCurrentPosition();
        Serial.printf("Spatel: eindschakelaar na %lu ms (%ld stappen)\n",
                      (unsigned long)verstreken, (long)stappenOmhoog);
        fase = losseOpdracht ? Fase::KLAAR : Fase::WACHT_BOVEN;
        sinds = millis();
      } else if (verstreken > SPATEL_HOME_MAX_MS) {
        fout("eindschakelaar niet bereikt binnen de maximale tijd");
      }
      break;

    case Fase::WACHT_BOVEN:
      if (verstreken >= SPATEL_WACHT_BOVEN_MS) {
        startOmlaag();  // altijd dezelfde vaste afstand, los van waar hij vertrok
      }
      break;

    case Fase::OMLAAG:
      if (!motor->isRunning()) {
        Serial.printf("Spatel: beneden na %lu ms\n", (unsigned long)verstreken);
        fase = losseOpdracht ? Fase::KLAAR : Fase::WACHT_ONDER;
        sinds = millis();
      } else if (!landen &&
                 motor->getCurrentPosition() - motor->targetPos() <= LANDEN_STAPPEN) {
        // Laatste stuk: zonder te stoppen vertragen, zacht op de kookplaat zakken
        landen = true;
        motor->setSpeedInHz(SPATEL_SNELHEID_LANDEN_HZ);
        motor->applySpeedAcceleration();
        Serial.println(F("Spatel: laatste stuk traag omlaag"));
      }
      break;

    case Fase::WACHT_ONDER:
      if (verstreken >= SPATEL_WACHT_ONDER_MS) {
        Serial.println(F("Spatel: kort omhoog"));
        beweeg(stappenVoor(SPATEL_KORT_OMHOOG_MS), Fase::KORT_OMHOOG, SPATEL_SNELHEID_TRAAG_HZ);
      }
      break;

    case Fase::KORT_OMHOOG:
      // Pas als de spatel helemaal omhoog is: traag flippen
      if (!motor->isRunning()) {
        fase = Fase::KLAAR;
        if (flipNaOptillen) {
          ServoMotor::naarPulsTraag(SERVO_FLIP_US, SERVO_FLIP_TRAAG_MS);
          Serial.println(F("Spatel: boven, flip start"));
        } else {
          Serial.println(F("Spatel: opgetild"));
        }
      }
      break;

    default:
      break;
  }
}

const char *faseNaam() {
  switch (fase) {
    case Fase::UIT:         return "UIT";
    case Fase::OMHOOG:      return "OMHOOG";
    case Fase::WACHT_BOVEN: return "WACHT (boven)";
    case Fase::OMLAAG:      return "OMLAAG";
    case Fase::WACHT_ONDER: return "WACHT (beneden)";
    case Fase::KORT_OMHOOG: return "KORT OMHOOG";
    case Fase::KLAAR:       return "KLAAR";
    case Fase::FOUT:        return "FOUT";
  }
  return "?";
}

}  // namespace SpatelMotor
