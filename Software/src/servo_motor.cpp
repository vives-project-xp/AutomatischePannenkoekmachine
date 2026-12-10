/*
 * servo_motor.cpp
 *
 * Stuurt de servo met de LEDC-hardware van de ESP32: 50 Hz, pulsbreedte
 * SERVO_MIN_US (0 graden) tot SERVO_MAX_US (180 graden).
 *
 * Een servo draait altijd op zijn eigen (maximale) snelheid naar de stand die
 * de puls aangeeft. Traag draaien gebeurt daarom door de puls in kleine
 * stapjes te verschuiven (naarPulsTraag + update), zonder te blokkeren.
 */
#include "servo_motor.h"

#include "config.h"

namespace {

constexpr uint8_t  KANAAL     = 0;      // LEDC-kanaal (FastAccelStepper gebruikt geen LEDC)
constexpr uint32_t FREQ_HZ    = 50;     // standaard servo: periode 20 ms
constexpr uint8_t  RESOLUTIE  = 16;     // bits
constexpr uint32_t PERIODE_US = 1000000UL / FREQ_HZ;

// Laatst gestuurde puls. Bij het opstarten krijgt de servo nog geen puls en
// staat hij normaal in de terugstand van de vorige run.
uint32_t huidigUs = SERVO_RUST_US;

// Trage beweging
bool traag = false;
uint32_t vanUs = 0;
uint32_t naarUs = 0;
uint32_t duurMs = 0;
uint32_t startMs = 0;

void schrijf(uint32_t pulsUs) {
  uint32_t duty = pulsUs * ((1UL << RESOLUTIE) - 1) / PERIODE_US;
  ledcWrite(KANAAL, duty);
  huidigUs = pulsUs;
}

}  // namespace

namespace ServoMotor {

void begin() {
  ledcSetup(KANAAL, FREQ_HZ, RESOLUTIE);
  ledcAttachPin(PIN_SERVO, KANAAL);
  ledcWrite(KANAAL, 0);  // geen puls: servo houdt nog geen positie vast
}

void zetPuls(uint32_t pulsUs) {
  traag = false;
  schrijf(pulsUs);
  Serial.printf("Servo: %lu us\n", (unsigned long)pulsUs);
}

void naarPulsTraag(uint32_t pulsUs, uint32_t ms) {
  vanUs = huidigUs;
  naarUs = pulsUs;
  duurMs = ms;
  startMs = millis();
  traag = true;
  schrijf(vanUs);
  Serial.printf("Servo: traag van %lu naar %lu us in %lu ms\n", (unsigned long)vanUs,
                (unsigned long)naarUs, (unsigned long)ms);
}

bool isBezig() { return traag; }

void update() {
  if (!traag) return;
  uint32_t verstreken = millis() - startMs;
  if (verstreken >= duurMs) {
    schrijf(naarUs);
    traag = false;
    Serial.printf("Servo: %lu us bereikt\n", (unsigned long)naarUs);
    return;
  }
  // Lineair tussen begin- en eindpuls
  int32_t verschil = (int32_t)naarUs - (int32_t)vanUs;
  uint32_t puls = (uint32_t)((int32_t)vanUs + verschil * (int32_t)verstreken / (int32_t)duurMs);
  if (puls != huidigUs) schrijf(puls);
}

void zetHoek(uint8_t graden) {
  if (graden > 180) graden = 180;
  uint32_t pulsUs = SERVO_MIN_US + (uint32_t)(SERVO_MAX_US - SERVO_MIN_US) * graden / 180;
  traag = false;
  schrijf(pulsUs);
  Serial.printf("Servo: %u graden (%lu us)\n", graden, (unsigned long)pulsUs);
}

}  // namespace ServoMotor
