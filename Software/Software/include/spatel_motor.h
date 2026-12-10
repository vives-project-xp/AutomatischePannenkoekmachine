/*
 * spatel_motor.h
 *
 * Motor 4 (STEP 23 / DIR 22) kantelt de spatel. De eindschakelaar op GPIO21
 * geeft de startpositie: spatel bijna volledig omhoog.
 *
 * start() (alleen bij TEST_ALLEEN_SPATEL) geeft de volledige testbeweging:
 *  1. omhoog tot de eindschakelaar (vanaf eender welke stand)
 *  2. 2 s wachten
 *  3. vaste afstand omlaag tot op de kookplaat, laatste stuk extra traag
 *  4. 1 s wachten
 *  5. kort omhoog
 *  6. servo naar 180 graden en stoppen
 *
 * Losse opdrachten voor de bandcyclus (daarna isKlaar() == true):
 *  naarBoven()     omhoog tot de eindschakelaar
 *  zakNaarPlaat()  vaste afstand omlaag tot op de kookplaat
 *  optillen(n)     n stappen omhoog, daarna servo naar 180 graden
 *  optillenZonderFlip(n)  n stappen omhoog, servo blijft staan (ophalen)
 * Niet-blokkerend: update() keert meteen terug.
 */
#pragma once

#include <Arduino.h>
#include <FastAccelStepper.h>

namespace SpatelMotor {

bool begin(FastAccelStepperEngine &engine);
void update();  // elke loop-doorgang aanroepen, blokkeert nooit

void start();   // volledige testbeweging starten
void stop();    // meteen stoppen

void naarBoven();
void zakNaarPlaat();
void optillen(int32_t stappen);
void optillenZonderFlip(int32_t stappen);
bool isKlaar();  // laatste opdracht afgerond
bool isFout();

const char *faseNaam();

}  // namespace SpatelMotor
