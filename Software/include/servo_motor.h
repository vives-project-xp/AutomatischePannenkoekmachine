/*
 * servo_motor.h
 *
 * Servo op GPIO32 (PWM 50 Hz).
 * Voeding (VCC/COM) komt niet van de ESP32, alleen het stuursignaal.
 */
#pragma once

#include <Arduino.h>

namespace ServoMotor {

void begin();                  // PWM instellen; nog geen puls (servo blijft los)
void update();                 // elke loop-doorgang aanroepen (trage beweging)

void zetHoek(uint8_t graden);  // 0..180, aan volle snelheid
void zetPuls(uint32_t pulsUs); // rechtstreeks een pulsbreedte, aan volle snelheid
// Traag naar een puls draaien: de puls schuift in 'ms' milliseconden lineair op
void naarPulsTraag(uint32_t pulsUs, uint32_t ms);
bool isBezig();                // trage beweging nog bezig

}  // namespace ServoMotor
