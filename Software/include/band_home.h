/*
 * band_home.h
 *
 * De twee bandmotoren doen altijd precies hetzelfde. De band heeft aan elk
 * uiteinde een eindschakelaar: startpositie 1 (rechts) en startpositie 2 (links).
 * Cyclus (een keer):
 *  1. spatel omhoog tot zijn eindschakelaar
 *  2. naar startpositie 1 (rechts)
 *  3. meteen naar positie 2; trechter open/dicht (= tijdstip T1)
 *  4. naar positie 1; trechter open/dicht op T2 = T1 + flipduur, min. 5 s wachten
 *  5. naar startpositie 2 (links)
 *  6. flip 1: naar positie 2 (gemeten vanaf startpositie 2), spatel beneden op
 *     T1 + 60 s, band 0,75 s richting startpositie 1, spatel 50 stappen omhoog, servo 180 graden
 *     en terug naar 0
 *  7. (alleen als BAND_AANTAL_FLIPS = 2) spatel omhoog, flip 2 op positie 1
 *     met spatel beneden op T2 + 60 s
 *  8. (alleen als BAND_OPHALEN) pannenkoek 1 en 2 ophalen: spatel beneden een
 *     baktijd na het einde van zijn flip, schuiven, 40 stappen omhoog, naar
 *     startpositie 2 (eindloop 16), daar flippen in het bord, servo terug
 *  9. stoppen
 */
#pragma once

#include <Arduino.h>
#include <FastAccelStepper.h>

class BandHome {
 public:
  enum class Fase : uint8_t {
    UIT, SPATEL_BOVEN, ZOEKT, NAAR_POS2, WACHT_1, NAAR_POS1, WACHT_T2, WACHT_2,
    NAAR_START2, NAAR_FLIP, WACHT_SPATEL, SPATEL_OMLAAG, TERUG_KORT,
    SPATEL_OPTILLEN, TERUG_VOOR_FLIP, NAAR_BORD, SERVO_180, SERVO_0, SPATEL_TERUG_BOVEN, KLAAR, FOUT
  };

  bool begin(FastAccelStepperEngine &engine);
  void update();  // elke loop-doorgang aanroepen, blokkeert nooit

  void start();   // cyclus starten (drivers aan, eerst spatel omhoog)
  void stop();    // meteen stoppen
  Fase fase() const { return _fase; }
  const char *faseNaam() const;

 private:
  void fout(const char *reden);
  void startHomen();
  void naarPositie(int32_t doel);
  void startFlip(uint8_t nummer);
  bool staatStil() const;
  bool trechterKlaar();
  uint8_t pannenkoek() const { return ((_flip - 1) % 2) + 1; }  // 1 of 2
  bool isOphalen() const { return _flip > 2; }                   // taak 3 en 4
  uint32_t zakMoment() const;  // millis waarop de spatel moet beginnen zakken

  FastAccelStepper *_m1 = nullptr;
  FastAccelStepper *_m2 = nullptr;
  Fase _fase = Fase::UIT;
  uint32_t _sinds = 0;
  uint32_t _t1 = 0;              // moment dat de eerste trechter (positie 2) opende
  uint8_t _flip = 0;             // taak: 1, 2 = flip pannenkoek 1, 2; 3, 4 = ophalen
  bool _schakelaarVrij = false;  // schakelaar is losgekomen tijdens beweging weg
  uint32_t _tGeflipt[2] = {0, 0};  // einde van de flip per pannenkoek (millis)
  bool _flipGeregistreerd = false; // einde van de huidige flip al genoteerd
  bool _opStart2 = false;          // band staat bewust op startpositie 2 (bord)
};
