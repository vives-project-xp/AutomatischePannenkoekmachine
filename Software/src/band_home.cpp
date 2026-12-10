/*
 * band_home.cpp
 *
 * Beide motoren krijgen altijd dezelfde opdracht. runForward() = naar rechts
 * (startpositie 1: S2, GPIO17), runBackward() = naar links (startpositie 2: S1, GPIO16).
 * Raakt de schakelaar, dan stoppen beide motoren meteen en is de positie 0.
 * Posities liggen een vast aantal stappen van de laatst bereikte
 * startpositie, berekend uit de looptijden (trapezium: afstand = v * (T - v/a)):
 *  - deeg: vanaf startpositie 1, weg = negatief
 *  - flippen: vanaf startpositie 2, weg = positief
 *
 * Timing (T1 = trechter op positie 2 opent):
 *  - trechter op positie 1 opent op T2 = T1 + flipDuur()
 *  - spatel beneden voor pannenkoek 1 op T1 + 60 s, voor pannenkoek 2 op T2 + 60 s
 * flipDuur() is de geschatte duur van een volledige flip plus BAND_TIJDMARGE_MS.
 * Voor elke flip wacht de band op de juiste positie tot het exacte moment.
 *
 * Ophalen (BAND_OPHALEN): taak 3 en 4 halen pannenkoek 1 en 2 op, telkens een
 * baktijd na het einde van hun flip, en flippen ze bij startpositie 2 in het bord.
 */
#include "band_home.h"

#include "config.h"
#include "safety.h"
#include "servo_motor.h"
#include "spatel_motor.h"
#include "trechter_motor.h"

namespace {

// Startpositie 1: S2 (GPIO17, rechts)
bool schakelaarStart1() { return Safety::s2Geraakt(); }

// Startpositie 2: S1 (GPIO16, links)
bool schakelaarStart2() { return Safety::s1Geraakt(); }

// Aantal stappen zodat een beweging 'ms' duurt
int32_t stappenVoor(uint32_t ms) {
  float t = ms / 1000.0f;
  float rampTijd = (float)BAND_HOME_SNELHEID_HZ / BAND_HOME_VERSNELLING;
  return lroundf(BAND_HOME_SNELHEID_HZ * (t - rampTijd));
}

// Wachttijd na het einde van het flipcommando tot de servo terugdraait:
// eerst de flipstand bereiken (aan volle snelheid ~SERVO_FLIP_DUUR_MS; bij een
// trage flip is hij er al), dan nog SERVO_WACHT_NA_FLIP_MS blijven staan.
uint32_t servoWachtNaFlipMs() {
  return (SERVO_FLIP_TRAAG_MS == 0 ? SERVO_FLIP_DUUR_MS : 0) + SERVO_WACHT_NA_FLIP_MS;
}

// Deegposities (vanaf startpositie 1, weg = negatief)
int32_t deegPositie1() { return -stappenVoor(BAND_POS1_MS); }
int32_t deegPositie2() { return deegPositie1() - stappenVoor(BAND_LOOPTIJD_MS); }

// Flipposities (vanaf startpositie 2, weg = positief). Pannenkoek 2 ligt
// precies de afstand positie 2 -> positie 1 verder dan pannenkoek 1.
int32_t flipPositie(uint8_t nummer) {
  int32_t pos = stappenVoor(BAND_FLIP_POS2_MS);
  if (nummer == 2) pos += deegPositie1() - deegPositie2();
  return pos;
}

// Geschatte duur van een flip: van spatel beneden (pannenkoek 1) tot spatel
// beneden (pannenkoek 2), plus reserve. Dit is ook de tijd tussen T1 en T2.
uint32_t flipDuurMs() {
  uint32_t bandRamp = 1000UL * BAND_HOME_SNELHEID_HZ / BAND_HOME_VERSNELLING;
  uint32_t spatelRampTraag = 1000UL * SPATEL_SNELHEID_TRAAG_HZ / SPATEL_VERSNELLING;
  uint32_t spatelRamp = 1000UL * SPATEL_SNELHEID_HZ / SPATEL_VERSNELLING;
  // Onder de pannenkoek schuiven, aan de hogere schuifsnelheid
  uint32_t t = (uint32_t)(stappenVoor(BAND_TERUG_KORT_MS) + BAND_SCHUIF_EXTRA_P1 +
                          (BAND_OPHALEN ? BAND_SCHUIF_EXTRA_OPHALEN : 0)) * 1000UL /
                   BAND_SCHUIF_SNELHEID_HZ +
               1000UL * BAND_SCHUIF_SNELHEID_HZ / BAND_HOME_VERSNELLING;
  t += SPATEL_STAPPEN_OPTILLEN * 1000UL / SPATEL_SNELHEID_TRAAG_HZ + spatelRampTraag;
  // Stukje terugrijden voor de flip, dan flip + rest van de wachttijd + terugdraaien
  t += (uint32_t)BAND_TERUG_VOOR_FLIP * 1000UL / BAND_HOME_SNELHEID_HZ + bandRamp;
  t += SERVO_FLIP_TRAAG_MS;  // flip na het optillen
  t += servoWachtNaFlipMs();
  t += SERVO_DRAAI_MS;
  t += (SPATEL_STAPPEN_OMLAAG - min(SPATEL_STAPPEN_OPTILLEN, SPATEL_STAPPEN_OPHALEN)) *
           1000UL / SPATEL_SNELHEID_HZ + spatelRamp;
  // Ophalen: extra rit met de pannenkoek naar het bord (startpositie 2)
  if (BAND_OPHALEN) {
    t += (uint32_t)(max(flipPositie(1), flipPositie(2)) + stappenVoor(BAND_TERUG_KORT_MS) +
                    BAND_SCHUIF_EXTRA_P1 + BAND_SCHUIF_EXTRA_OPHALEN) * 1000UL /
                       BAND_HOME_SNELHEID_HZ + bandRamp;
  }
  // Band naar de volgende flippositie: ruim geschat als de volle afstand
  t += (uint32_t)max(flipPositie(1), flipPositie(2)) * 1000UL / BAND_HOME_SNELHEID_HZ + bandRamp;
  t += SPATEL_OMLAAG_DUUR_MS;
  t += BAND_TIJDMARGE_MS;
  return t;
}

// Moment (ms na T1) waarop de spatel moet zakken voor pannenkoek 'nummer'
uint32_t zakMomentMs(uint8_t nummer) {
  return (nummer - 1) * flipDuurMs() + BAND_BAKTIJD_MS - SPATEL_OMLAAG_DUUR_MS;
}

// Moment (ms na T1) waarop de band positie 2 verlaat, zodat hij ruim voor
// T2 op positie 1 staat (0,5 s reserve)
uint32_t vertrekPos2Ms() {
  uint32_t nodig = BAND_LOOPTIJD_MS + 500;
  return flipDuurMs() > nodig ? flipDuurMs() - nodig : 0;
}

}  // namespace

bool BandHome::begin(FastAccelStepperEngine &engine) {
  _m1 = engine.stepperConnectToPin(PIN_STEP_BAND);
  _m2 = engine.stepperConnectToPin(PIN_STEP_BAND2);
  if (_m1 == nullptr || _m2 == nullptr) return false;

  // runForward() = naar rechts (startpositie 1)
  _m1->setDirectionPin(PIN_DIR_BAND, BAND_RECHTS_DIR_HOOG);
  _m2->setDirectionPin(PIN_DIR_BAND2, BAND_RECHTS_DIR_HOOG != BAND_MOTOR2_OMGEKEERD);
  for (FastAccelStepper *m : {_m1, _m2}) {
    m->setSpeedInHz(BAND_HOME_SNELHEID_HZ);
    m->setAcceleration(BAND_HOME_VERSNELLING);
  }
  // EN is gedeeld en wordt door Safety beheerd: bewust geen setEnablePin().
  return true;
}

void BandHome::start() {
  if (_m1 == nullptr || _m2 == nullptr) return;
  if (!Safety::zetDrivers(true)) {
    Serial.println(F("Band: noodstop actief, niet gestart."));
    return;
  }
  // Normale bandsnelheid (kan nog op schuifsnelheid staan na een onderbreking)
  _m1->setSpeedInHz(BAND_HOME_SNELHEID_HZ);
  _m2->setSpeedInHz(BAND_HOME_SNELHEID_HZ);
  _opStart2 = false;
  // Test zonder trechter: de band mag al op startpositie 2 staan bij de start
  if (TEST_ZONDER_TRECHTER) _opStart2 = schakelaarStart2();
  _tGeflipt[0] = _tGeflipt[1] = 0;
  Serial.printf("Band: start cyclus (tijd tussen trechter 1 en 2: %lu ms)\n",
                (unsigned long)flipDuurMs());
  // Eerst de spatel omhoog tot zijn eindschakelaar, daarna pas de band
  SpatelMotor::naarBoven();
  _fase = Fase::SPATEL_BOVEN;
  _sinds = millis();
}

void BandHome::startHomen() {
  _sinds = millis();
  if (schakelaarStart1()) {
    // Staat al op startpositie 1: meteen naar positie 2
    _m1->setCurrentPosition(0);
    _m2->setCurrentPosition(0);
    Serial.println(F("Band: staat al op startpositie 1, naar positie 2"));
    naarPositie(deegPositie2());
    if (_fase != Fase::FOUT) _fase = Fase::NAAR_POS2;
    return;
  }
  Serial.println(F("Band: naar startpositie 1 (rechts)..."));
  _m1->runForward();
  _m2->runForward();
  _fase = Fase::ZOEKT;
}

void BandHome::stop() {
  if (_m1 == nullptr) return;
  _m1->forceStop();
  _m2->forceStop();
  TrechterMotor::stop();
  SpatelMotor::stop();
  _fase = Fase::UIT;
  Serial.println(F("Band: gestopt"));
}

void BandHome::fout(const char *reden) {
  _m1->forceStop();
  _m2->forceStop();
  TrechterMotor::stop();
  SpatelMotor::stop();
  _fase = Fase::FOUT;
  Serial.printf("!! Band gestopt: %s\n", reden);
}

void BandHome::naarPositie(int32_t doel) {
  // Direct na elkaar starten voor een gelijktijdige beweging
  auto r1 = _m1->moveTo(doel);
  auto r2 = _m2->moveTo(doel);
  if (r1 != MOVE_OK || r2 != MOVE_OK) {
    fout("move mislukt");
    return;
  }
  _schakelaarVrij = false;
  _sinds = millis();
}

void BandHome::startFlip(uint8_t nummer) {
  _flip = nummer;
  Serial.printf("Band: naar pannenkoek %u om hem te %s\n", pannenkoek(),
                isOphalen() ? "ophalen" : "flippen");
  naarPositie(flipPositie(pannenkoek()));
  if (_fase != Fase::FOUT) _fase = Fase::NAAR_FLIP;
}

uint32_t BandHome::zakMoment() const {
  if (TEST_ZONDER_TRECHTER) return millis();  // test: niet wachten, meteen zakken
  if (isOphalen()) {
    // Tweede kant even lang als de eerste: baktijd na het einde van de flip
    return _tGeflipt[pannenkoek() - 1] + BAND_BAKTIJD_MS - SPATEL_OMLAAG_DUUR_MS;
  }
  return _t1 + zakMomentMs(_flip);
}

bool BandHome::staatStil() const {
  return !_m1->isRunning() && !_m2->isRunning();
}

// Trechter weer dicht? Is hij onverwacht gestopt, dan is dat een fout.
bool BandHome::trechterKlaar() {
  if (!TrechterMotor::isKlaar()) {
    if (!TrechterMotor::isBezig()) fout("trechtermotor is gestopt");
    return false;
  }
  return true;
}

void BandHome::update() {
  if (_m1 == nullptr) return;
  if (_fase == Fase::UIT || _fase == Fase::KLAAR || _fase == Fase::FOUT) return;

  if (Safety::vergrendeld()) {
    fout("noodstop / geen 24 V");
    return;
  }
  if (SpatelMotor::isFout()) {
    fout("spatel gestopt");
    return;
  }
  // Beveiliging: de eindloop van startpositie 2 mag alleen geraakt worden bij
  // de ritten ernaartoe, bij het vertrek ervan (naar de flippositie) en zolang
  // de band daar bewust staat (bij het bord).
  if (!schakelaarStart2()) _opStart2 = false;
  if (schakelaarStart2() && !_opStart2 && _fase != Fase::NAAR_START2 &&
      _fase != Fase::NAAR_FLIP && _fase != Fase::NAAR_BORD) {
    fout("eindloop startpositie 2 ingedrukt (beveiliging)");
    return;
  }

  uint32_t sindsT1 = millis() - _t1;

  switch (_fase) {
    case Fase::SPATEL_BOVEN:
      if (SpatelMotor::isKlaar()) {
        if (TEST_ZONDER_TRECHTER) {
          // Test: geen deeg, meteen naar startpositie 2 en dan flippen
          Serial.println(F("Band: TEST zonder trechter, naar startpositie 2 (links)..."));
          _t1 = millis();
          _m1->runBackward();
          _m2->runBackward();
          _fase = Fase::NAAR_START2;
          _sinds = millis();
        } else {
          startHomen();
        }
      }
      break;

    case Fase::ZOEKT:
    case Fase::NAAR_START2: {
      bool raakt = (_fase == Fase::ZOEKT) ? schakelaarStart1() : schakelaarStart2();
      if (raakt) {
        _m1->forceStop();
        _m2->forceStop();
        _m1->setCurrentPosition(0);
        _m2->setCurrentPosition(0);
        if (_fase == Fase::ZOEKT) {
          Serial.printf("Band: startpositie 1 bereikt na %lu ms, naar positie 2\n",
                        (unsigned long)(millis() - _sinds));
          naarPositie(deegPositie2());
          if (_fase != Fase::FOUT) _fase = Fase::NAAR_POS2;
        } else {
          Serial.printf("Band: startpositie 2 bereikt na %lu ms (%lu ms na T1)\n",
                        (unsigned long)(millis() - _sinds), (unsigned long)sindsT1);
          startFlip(1);
        }
      } else if (millis() - _sinds > BAND_HOME_MAX_MS) {
        fout("eindschakelaar niet bereikt binnen de maximale tijd");
      }
      break;
    }

    case Fase::NAAR_POS2:
    case Fase::NAAR_POS1:
    case Fase::NAAR_FLIP: {
      // Vertrekt de band vanaf een schakelaar, dan komt die pas na een stukje
      // vrij. Raakt hij daarna opnieuw, dan klopt er iets niet.
      // Deeg: kant van startpositie 1; flippen: kant van startpositie 2.
      bool geraakt = (_fase == Fase::NAAR_FLIP) ? schakelaarStart2() : schakelaarStart1();
      if (!geraakt) {
        _schakelaarVrij = true;
      } else if (_schakelaarVrij) {
        fout("eindschakelaar geraakt tijdens beweging (of kabel los)");
        break;
      }
      if (staatStil()) {
        if (!_schakelaarVrij) {
          fout("eindschakelaar bleef ingedrukt tijdens beweging (beweging te kort?)");
          break;
        }
        if (_fase == Fase::NAAR_POS2) {
          _t1 = millis();  // begin van de baktijd van pannenkoek 1
          Serial.printf("Band: positie 2, trechter opent (T1). Trechter op positie 1 op %lu ms\n",
                        (unsigned long)flipDuurMs());
          _fase = Fase::WACHT_1;
          if (!TrechterMotor::start()) fout("trechtermotor kon niet starten");
        } else if (_fase == Fase::NAAR_POS1) {
          Serial.printf("Band: op positie 1 (%lu ms na T1), wacht op trechter 2\n",
                        (unsigned long)sindsT1);
          _fase = Fase::WACHT_T2;
        } else {
          Serial.printf("Band: bij pannenkoek %u (%lu ms na T1), spatel zakt op %lu ms\n",
                        pannenkoek(), (unsigned long)sindsT1,
                        (unsigned long)(zakMoment() - _t1));
          _fase = Fase::WACHT_SPATEL;
        }
      }
      break;
    }

    case Fase::WACHT_1:
      if (trechterKlaar() && sindsT1 >= vertrekPos2Ms()) {
        Serial.println(F("Band: naar positie 1"));
        naarPositie(deegPositie1());
        if (_fase != Fase::FOUT) _fase = Fase::NAAR_POS1;
      }
      break;

    case Fase::WACHT_T2:
      if (sindsT1 >= flipDuurMs()) {
        Serial.printf("Band: trechter 2 opent (T2 = %lu ms na T1)\n", (unsigned long)sindsT1);
        _fase = Fase::WACHT_2;
        _sinds = millis();
        if (!TrechterMotor::start()) fout("trechtermotor kon niet starten");
      }
      break;

    case Fase::WACHT_2:
      if (trechterKlaar() && millis() - _sinds >= BAND_WACHT_UIT_MS) {
        Serial.println(F("Band: naar startpositie 2 (links)..."));
        _m1->runBackward();
        _m2->runBackward();
        _fase = Fase::NAAR_START2;
        _sinds = millis();
      }
      break;

    case Fase::WACHT_SPATEL: {
      int32_t teLaat = (int32_t)(millis() - zakMoment());
      if (teLaat >= 0) {
        if (teLaat > 100) {
          Serial.printf("!! Band: %ld ms te laat voor de spatel (verhoog BAND_TIJDMARGE_MS)\n",
                        (long)teLaat);
        }
        SpatelMotor::zakNaarPlaat();
        _fase = Fase::SPATEL_OMLAAG;
      }
      break;
    }

    case Fase::SPATEL_OMLAAG:
      if (SpatelMotor::isKlaar()) {
        if (isOphalen()) {
          Serial.printf("Band: spatel beneden %lu ms na flip %u (doel %lu ms)\n",
                        (unsigned long)(millis() - _tGeflipt[pannenkoek() - 1]), pannenkoek(),
                        (unsigned long)BAND_BAKTIJD_MS);
        } else {
          uint32_t trechterMoment = (_flip == 1) ? 0 : flipDuurMs();
          Serial.printf("Band: spatel beneden %lu ms na trechter %u (doel %lu ms)\n",
                        (unsigned long)(sindsT1 - trechterMoment), _flip,
                        (unsigned long)BAND_BAKTIJD_MS);
        }
        // Band schuift onder de pannenkoek, richting startpositie 1 (= positief).
        // Afstand berekend aan de normale snelheid, afgelegd aan de schuifsnelheid.
        int32_t stappen = stappenVoor(BAND_TERUG_KORT_MS);
        if (pannenkoek() == 1) stappen += BAND_SCHUIF_EXTRA_P1;  // pannenkoek 1: ~1 cm verder
        if (isOphalen()) stappen += BAND_SCHUIF_EXTRA_OPHALEN;   // ophalen: ~1,5 cm verder
        _m1->setSpeedInHz(BAND_SCHUIF_SNELHEID_HZ);
        _m2->setSpeedInHz(BAND_SCHUIF_SNELHEID_HZ);
        Serial.printf("Band: %ld stappen schuiven aan %lu stappen/s\n", (long)stappen,
                      (unsigned long)BAND_SCHUIF_SNELHEID_HZ);
        if (_m1->move(stappen) != MOVE_OK || _m2->move(stappen) != MOVE_OK) {
          fout("move mislukt");
          break;
        }
        _fase = Fase::TERUG_KORT;
        _sinds = millis();
      }
      break;

    case Fase::TERUG_KORT: {
      bool klaar = staatStil();
      if (schakelaarStart1()) {
        // Startpositie 1 bereikt voor de tijd om is: daar stoppen
        _m1->forceStop();
        _m2->forceStop();
        Serial.println(F("Band: startpositie 1 bereikt tijdens korte beweging"));
        klaar = true;
      }
      if (klaar) {
        // Terug naar de normale bandsnelheid voor alle andere bewegingen
        _m1->setSpeedInHz(BAND_HOME_SNELHEID_HZ);
        _m2->setSpeedInHz(BAND_HOME_SNELHEID_HZ);
        Serial.printf("Band: %lu ms geschoven, spatel omhoog\n", (unsigned long)(millis() - _sinds));
        if (isOphalen()) {
          SpatelMotor::optillenZonderFlip(SPATEL_STAPPEN_OPHALEN);  // flip pas bij het bord
        } else {
          // Flip pas na het terugrijden (BAND_TERUG_VOOR_FLIP)
          SpatelMotor::optillenZonderFlip(SPATEL_STAPPEN_OPTILLEN);
        }
        _fase = Fase::SPATEL_OPTILLEN;
      }
      break;
    }

    case Fase::SPATEL_OPTILLEN:
      if (SpatelMotor::isKlaar()) {
        if (isOphalen()) {
          // Met de pannenkoek op de spatel naar het bord (eindloop 16)
          Serial.println(F("Band: naar het bord (startpositie 2)..."));
          _m1->runBackward();
          _m2->runBackward();
          _fase = Fase::NAAR_BORD;
          _sinds = millis();
        } else {
          // Spatel is boven: eerst een stukje terug (richting startpositie 2)
          Serial.printf("Band: %ld stappen terug voor de flip\n", (long)BAND_TERUG_VOOR_FLIP);
          if (_m1->move(-BAND_TERUG_VOOR_FLIP) != MOVE_OK ||
              _m2->move(-BAND_TERUG_VOOR_FLIP) != MOVE_OK) {
            fout("move mislukt");
            break;
          }
          _fase = Fase::TERUG_VOOR_FLIP;
          _sinds = millis();
        }
      }
      break;

    case Fase::TERUG_VOOR_FLIP:
      if (staatStil()) {
        // Pas nu de servo laten flippen
        ServoMotor::naarPulsTraag(SERVO_FLIP_US, SERVO_FLIP_TRAAG_MS);
        _flipGeregistreerd = false;
        _fase = Fase::SERVO_180;
        _sinds = millis();
      }
      break;

    case Fase::NAAR_BORD:
      if (schakelaarStart2()) {
        _m1->forceStop();
        _m2->forceStop();
        _m1->setCurrentPosition(0);
        _m2->setCurrentPosition(0);
        _opStart2 = true;
        Serial.printf("Band: bij het bord, pannenkoek %u flippen\n", pannenkoek());
        ServoMotor::naarPulsTraag(SERVO_FLIP_US, SERVO_FLIP_TRAAG_MS);
        _flipGeregistreerd = true;  // dit is geen flip op de plaat
        _fase = Fase::SERVO_180;
        _sinds = millis();
      } else if (millis() - _sinds > BAND_HOME_MAX_MS) {
        fout("eindschakelaar niet bereikt binnen de maximale tijd");
      }
      break;

    case Fase::SERVO_180:
      // Wachten tot de trage flip klaar is, daarna nog even laten uitdraaien
      if (ServoMotor::isBezig()) {
        _sinds = millis();
      } else if (!_flipGeregistreerd) {
        // Einde van de flip op de plaat: vanaf nu bakt de tweede kant
        _flipGeregistreerd = true;
        _tGeflipt[pannenkoek() - 1] = millis();
        Serial.printf("Band: pannenkoek %u geflipt (%lu ms na T1)\n", pannenkoek(),
                      (unsigned long)sindsT1);
      } else if (millis() - _sinds >= servoWachtNaFlipMs()) {
        ServoMotor::zetPuls(SERVO_RUST_US);  // SERVO_TERUG_GRADEN terug
        _fase = Fase::SERVO_0;
        _sinds = millis();
      }
      break;

    case Fase::SERVO_0:
      if (millis() - _sinds >= SERVO_DRAAI_MS) {
        uint8_t laatste = BAND_OPHALEN ? 4 : BAND_AANTAL_FLIPS;
        if (_flip < laatste) {
          SpatelMotor::naarBoven();  // klaar maken voor de volgende taak
          _fase = Fase::SPATEL_TERUG_BOVEN;
        } else if (BAND_HERHALEN) {
          // Opnieuw beginnen zolang de AAN-schakelaar aan staat (UIT -> stop()).
          Serial.println(F("Band: beide pannenkoeken in het bord, nieuwe cyclus"));
          start();  // spatel naar eindloop, dan band homen, ...
          // De band staat nog bewust op startpositie 2: niet als fout zien.
          // Wordt vanzelf vrijgegeven zodra de band ervan wegrijdt.
          _opStart2 = schakelaarStart2();
        } else {
          _fase = Fase::KLAAR;
          Serial.println(BAND_OPHALEN ? F("Band: beide pannenkoeken in het bord, programma gestopt")
                                      : F("Band: flips gedaan, programma gestopt"));
        }
      }
      break;

    case Fase::SPATEL_TERUG_BOVEN:
      if (SpatelMotor::isKlaar()) startFlip(_flip + 1);
      break;

    default:
      break;
  }
}

const char *BandHome::faseNaam() const {
  switch (_fase) {
    case Fase::UIT:                return "UIT";
    case Fase::SPATEL_BOVEN:       return "SPATEL OMHOOG";
    case Fase::ZOEKT:              return "NAAR STARTPOSITIE 1";
    case Fase::NAAR_POS2:          return "NAAR POSITIE 2 (deeg)";
    case Fase::WACHT_1:            return "WACHT (positie 2, trechter 1)";
    case Fase::NAAR_POS1:          return "NAAR POSITIE 1 (deeg)";
    case Fase::WACHT_T2:           return "WACHT OP MOMENT TRECHTER 2";
    case Fase::WACHT_2:            return "WACHT (positie 1, trechter 2)";
    case Fase::NAAR_START2:        return "NAAR STARTPOSITIE 2";
    case Fase::NAAR_FLIP:          return "NAAR FLIPPOSITIE";
    case Fase::WACHT_SPATEL:       return "WACHT OP BAKTIJD";
    case Fase::SPATEL_OMLAAG:      return "SPATEL ZAKT";
    case Fase::TERUG_KORT:         return "BAND KORT TERUG";
    case Fase::SPATEL_OPTILLEN:    return "SPATEL OMHOOG";
    case Fase::TERUG_VOOR_FLIP:    return "TERUG VOOR FLIP";
    case Fase::NAAR_BORD:          return "NAAR HET BORD";
    case Fase::SERVO_180:          return "SERVO 180";
    case Fase::SERVO_0:            return "SERVO TERUG NAAR 0";
    case Fase::SPATEL_TERUG_BOVEN: return "SPATEL NAAR EINDSCHAKELAAR";
    case Fase::KLAAR:              return "KLAAR";
    case Fase::FOUT:               return "FOUT";
  }
  return "?";
}
