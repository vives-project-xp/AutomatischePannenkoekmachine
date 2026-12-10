/*
 * config.h
 *
 * Alle pinnen en instelbare constanten van de pannenkoekmachine op een plek.
 * Wil je iets aan de hardware of de afstelling wijzigen (pin, snelheid,
 * slaglengte, draairichting), dan doe je dat hier en nergens anders.
 */
#pragma once

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pinnen
// ---------------------------------------------------------------------------
constexpr uint8_t PIN_STEP_BAND  = 18;  // STEP bandmotor 1
constexpr uint8_t PIN_DIR_BAND   = 19;  // DIR bandmotor 1
constexpr uint8_t PIN_STEP_BAND2 = 25;  // STEP bandmotor 2
constexpr uint8_t PIN_DIR_BAND2  = 26;  // DIR bandmotor 2
constexpr uint8_t PIN_STEP_M3    = 27;  // STEP motor 3 (trechter)
constexpr uint8_t PIN_DIR_M3     = 14;  // DIR motor 3 (trechter)
constexpr uint8_t PIN_STEP_M4    = 23;  // STEP motor 4 (spatel)
constexpr uint8_t PIN_DIR_M4     = 22;  // DIR motor 4 (spatel)
constexpr uint8_t PIN_SPATEL_HOME = 21; // eindschakelaar spatel (NC naar GND)
constexpr uint8_t PIN_SERVO      = 32;  // servo PWM
constexpr uint8_t PIN_AAN_UIT     = 33;  // AAN/UIT-schakelaar (naar GND, interne pull-up)
// true = schakelaar AAN trekt de pin naar GND (LAAG). Werkt hij omgekeerd: false.
constexpr bool AAN_UIT_AAN_IS_LAAG = true;
constexpr uint8_t PIN_EN_DRIVERS = 13;  // EN van ALLE drivers, actief LAAG
constexpr uint8_t PIN_S1_HOME    = 16;  // eindschakelaar S1, startpositie 2 links (NC naar GND)
constexpr uint8_t PIN_S2_HOME    = 17;  // eindschakelaar S2, startpositie 1 rechts (NC naar GND)
constexpr uint8_t PIN_NOODSTOP   = 35;  // 24V-detectie (input-only)

// Trechtermotoren (DRV8825, RESET en SLP op 3V3)
constexpr uint8_t PIN_STEP_TRECHTER1 = 18;
constexpr uint8_t PIN_DIR_TRECHTER1  = 19;
constexpr uint8_t PIN_STEP_TRECHTER2 = 25;
constexpr uint8_t PIN_DIR_TRECHTER2  = 26;

// Gereserveerd voor latere uitbreidingen (nog niet gebruikt):
//   I2C en de SSR bakplaat hebben nieuwe pinnen nodig (21-23 zijn in gebruik)
//   34       NTC temperatuurmeting
// Niet gebruiken: 0, 2, 5, 12, 15 (strapping) en 6-11 (flash).

// ---------------------------------------------------------------------------
// Mechanica van de band
// ---------------------------------------------------------------------------
// 200 stappen/omw * 16 microstappen = 3200 stappen/omw
// GT2-riem, 20 tanden * 2 mm = 40 mm/omw  ->  3200 / 40 = 80 stappen/mm
constexpr float STEPS_PER_MM = 80.0f;

constexpr float SLAGLENGTE_MM = 600.0f;  // bruikbare slag (nog na te meten)

// Draairichting: true = DIR hoog laat de positie oplopen (weg van S1).
// Rijdt de brug bij 'home' WEG van S1, zet dit dan op false.
constexpr bool DIR_HOOG_TELT_OP = true;
// Zelfde voor bandmotor 2. Draait die tegen motor 1 in, zet dit dan op false.
constexpr bool DIR2_HOOG_TELT_OP = true;

// ---------------------------------------------------------------------------
// Bewegingsprofiel
// ---------------------------------------------------------------------------
constexpr float MAX_SNELHEID_MM_S  = 5.0f;    // startwaarde na opstarten (laag voor de test)
constexpr float VERSNELLING_MM_S2  = 50.0f;   // startwaarde na opstarten

// Bovengrenzen voor de commando's 'speed' en 'accel' (tegen typfouten)
constexpr float SNELHEID_LIMIET_MM_S   = 200.0f;
constexpr float VERSNELLING_LIMIET_MM_S2 = 2000.0f;

// Motor 3 (trechter): op positie 1 en 2 open (0,5 s), 3 s wachten, dicht (0,5 s)
constexpr uint32_t TRECHTER_M_SNELHEID_HZ = 200;   // stappen/s
constexpr uint32_t TRECHTER_M_VERSNELLING = 4000;  // stappen/s2
constexpr uint32_t TRECHTER_M_DRAAI_MS    = 500;   // duur van openen en van sluiten
constexpr uint32_t TRECHTER_M_WACHT_MS    = 1000;  // trechter open laten
constexpr bool TRECHTER_M_RICHTING_OMGEKEERD = true;  // draairichting omkeren

// Motor 4 (spatel): omhoog tot de eindschakelaar, 2 s, evenveel omlaag, 1 s,
// 1 s omhoog, servo naar 180 graden
constexpr uint32_t SPATEL_SNELHEID_HZ = 200;        // stappen/s, alleen omhoog naar de eindschakelaar (genoeg kracht)
constexpr uint32_t SPATEL_SNELHEID_TRAAG_HZ = 100;  // stappen/s voor alle andere bewegingen (omlaag, kort omhoog)
constexpr uint32_t SPATEL_VERSNELLING = 4000;   // stappen/s2
constexpr uint32_t SPATEL_HOME_MAX_MS = 20000;  // time-out als de schakelaar niet komt
constexpr uint32_t SPATEL_WACHT_BOVEN_MS = 2000;   // wachten op de eindschakelaar
constexpr uint32_t SPATEL_WACHT_ONDER_MS = 1000;   // wachten beneden
// Vaste afstand van de eindschakelaar omlaag tot op de kookplaat (gemeten:
// 185 + 10 stappen). Omlaag start altijd vanaf de eindschakelaar.
constexpr int32_t SPATEL_STAPPEN_OMLAAG = 195;
// Laatste stuk omlaag extra traag, zodat de spatel zacht op de kookplaat zakt
constexpr uint32_t SPATEL_SNELHEID_LANDEN_HZ = 50;  // stappen/s (helft van TRAAG)
constexpr uint32_t SPATEL_LANDEN_MS = 1000;         // zo lang duurt het trage laatste stuk
constexpr uint32_t SPATEL_KORT_OMHOOG_MS = 400;    // daarna zo lang omhoog

// Servo (GPIO32): pulsbreedte voor 0 en 180 graden. Draait hij niet de
// volle 180 graden, pas deze dan aan (veel servo's: 500..2500 of 1000..2000).
constexpr uint32_t SERVO_MIN_US = 500;
constexpr uint32_t SERVO_MAX_US = 2500;
// Flip: de servo draait naar de flipstand en daarna SERVO_TERUG_GRADEN terug.
// Gemeten: 1000 us verschil in puls = 180 graden.
constexpr uint32_t SERVO_FLIP_US = 2500;          // flipstand
constexpr uint32_t SERVO_US_PER_180_GRADEN = 1000;
constexpr uint32_t SERVO_TERUG_GRADEN = 173;      // zoveel graden terug na de flip
constexpr uint32_t SERVO_RUST_US =
    SERVO_FLIP_US - SERVO_TERUG_GRADEN * SERVO_US_PER_180_GRADEN / 180;  // 173 graden = 1539 us
// Draait de spatel omlaag i.p.v. omhoog naar de eindschakelaar? Zet dit om.
constexpr bool SPATEL_OMHOOG_DIR_HOOG = true;

// Test: alleen de spatel laten werken, motor 1, 2 en 3 blijven stil.
// Zet op false om de bandcyclus (met trechter) weer te gebruiken.
constexpr bool TEST_ALLEEN_SPATEL = false;

// ---------------------------------------------------------------------------
// Trechter: heen, wachten, terug, wachten, herhalen
// ---------------------------------------------------------------------------
constexpr uint32_t TRECHTER_SNELHEID_HZ = 800;   // stappen/s (half zo snel als eerst)
constexpr uint32_t TRECHTER_VERSNELLING = 4000;  // stappen/s2
constexpr uint32_t TRECHTER_LOOPTIJD_MS = 3000;  // heen en terug duren elk 3 s
constexpr uint32_t TRECHTER_WACHT_UIT_MS  = 5000;   // wachttijd op de verre positie
constexpr uint32_t TRECHTER_WACHT_THUIS_MS = 15000; // wachttijd op de beginpositie
// Draairichting heen. Beweegt de trechter eerst de verkeerde kant op: omdraaien.
constexpr bool TRECHTER_HEEN_HOOG = true;
// Motor 2 staat gespiegeld; zet op true als die tegen motor 1 in draait.
constexpr bool TRECHTER_MOTOR2_OMGEKEERD = false;

// ---------------------------------------------------------------------------
// Bandmotoren: naar de startpositie (rechts)
// ---------------------------------------------------------------------------
constexpr uint32_t BAND_HOME_SNELHEID_HZ = 500;   // stappen/s
constexpr uint32_t BAND_HOME_VERSNELLING = 4000;   // stappen/s2
constexpr uint32_t BAND_HOME_MAX_MS      = 60000;  // time-out als de schakelaar niet komt
// Deeg: posities gemeten vanaf startpositie 1 (rechts)
constexpr uint32_t BAND_POS1_MS        = 500;   // startpositie 1 -> positie 1
constexpr uint32_t BAND_LOOPTIJD_MS    = 1500;  // positie 1 -> positie 2
constexpr uint32_t BAND_WACHT_UIT_MS   = 5000;  // min. wachten na de laatste trechter
// Flippen: posities gemeten vanaf startpositie 2 (links)
constexpr uint32_t BAND_FLIP_POS2_MS   = 500;   // startpositie 2 -> pannenkoek 1 (deeg op positie 2)
// Pannenkoek 2 ligt precies zoveel verder als de band tussen de twee
// trechters reed (positie 2 -> positie 1); dat wordt automatisch berekend.
// Na zoveel flips stopt het programma (1 = alleen pannenkoek 1, 2 = beide)
constexpr uint8_t BAND_AANTAL_FLIPS    = 2;
// Na de 2 flips beide pannenkoeken ophalen en bij startpositie 2 (eindloop 16)
// in het bord flippen. De tweede kant bakt even lang als de eerste
// (BAND_BAKTIJD_MS na het einde van de flip). Daarna stopt het programma.
constexpr bool BAND_OPHALEN            = true;
// Bakken: elke pannenkoek wordt precies BAND_BAKTIJD_MS na het openen van
// zijn trechter geflipt (spatel beneden). De tijd tussen trechter 1 en 2 wordt
// zo berekend dat de spatel na flip 1 op tijd klaar is voor flip 2.
constexpr uint32_t BAND_BAKTIJD_MS     = 70000;  // 1 min 10 s
// Gemeten duur van het zakken van de spatel (eindschakelaar -> kookplaat).
// Komt hij te vroeg/laat beneden, pas dit aan (de log toont de echte tijd).
constexpr uint32_t SPATEL_OMLAAG_DUUR_MS = 3900;
// Reservetijd bovenop de geschatte duur van een flip; die wordt voor elke
// flip weggewacht, zodat de 60 s exact uitkomt.
constexpr uint32_t BAND_TIJDMARGE_MS   = 2000;
// Na het zakken van de spatel schuift de band de pannenkoek op de spatel,
// richting startpositie 1. Afstand = zoveel als de band in BAND_TERUG_KORT_MS
// aflegt aan de normale snelheid; die afstand wordt sneller afgelegd.
constexpr uint32_t BAND_TERUG_KORT_MS  = 1250;
constexpr uint32_t BAND_SCHUIF_SNELHEID_HZ = 1000;  // stappen/s (normaal 500)
// Pannenkoek 1: zoveel stappen extra onder de pannenkoek schuiven (~1 cm).
// Geschat: volle stappen, GT2-riem 20 tanden = 200 / 40 mm = 5 stappen/mm.
constexpr int32_t BAND_SCHUIF_EXTRA_P1 = 50;
// Ophalen (voor het bord): beide pannenkoeken zoveel stappen extra schuiven (~1,5 cm),
// bovenop de gewone afstand (en bovenop BAND_SCHUIF_EXTRA_P1 voor pannenkoek 1).
constexpr int32_t BAND_SCHUIF_EXTRA_OPHALEN = 75;
// Na het ophalen de volledige cyclus herhalen zolang de AAN-schakelaar aan staat
// (false = na de tweede pannenkoek stoppen). Werkt alleen met BAND_OPHALEN = true.
constexpr bool BAND_HERHALEN = true;
// Daarna spatel zoveel stappen omhoog, dan servo naar 180 graden
constexpr int32_t SPATEL_STAPPEN_OPTILLEN = 50;
// Flip: na het optillen rijdt de band zoveel stappen terug (richting startpositie 2,
// tegengesteld aan het schuiven) en pas daarna draait de servo. ~2 cm bij 5 stappen/mm.
// 0 = niet terugrijden.
constexpr int32_t BAND_TERUG_VOOR_FLIP = 300;  // ~6 cm (was 100)
// TEST zonder deeg: geen trechter en geen baktijd. Spatel omhoog, band naar
// startpositie 2, dan meteen beide flips na elkaar. false = normale cyclus.
constexpr bool TEST_ZONDER_TRECHTER = false;
// Ophalen: spatel zoveel stappen omhoog voor de rit naar het bord
constexpr int32_t SPATEL_STAPPEN_OPHALEN = 40;
// Zo lang wachten na elk servocommando (180 graden en terug naar 0)
constexpr uint32_t SERVO_DRAAI_MS      = 1000;
// Zo lang heeft de servo nodig om aan volle snelheid naar de flipstand te
// draaien (geschat). De flip gebeurt na het optillen.
constexpr uint32_t SERVO_FLIP_DUUR_MS  = 500;
// Duur van de flip: 0 = volle snelheid van de servo (was 500, daarvoor 1000)
constexpr uint32_t SERVO_FLIP_TRAAG_MS = 0;
// Na het flippen zo lang in de flipstand blijven staan voor de servo terugdraait
constexpr uint32_t SERVO_WACHT_NA_FLIP_MS = 1000;
// Eindschakelaars aan de twee uiteinden van de band:
// S2 (GPIO17) = startpositie 1 (rechts), S1 (GPIO16) = startpositie 2 (links).
// Draaien de motoren naar links i.p.v. rechts: zet dit om.
constexpr bool BAND_RECHTS_DIR_HOOG = false;
// Motor 2 staat gespiegeld; zet op true als die tegen motor 1 in draait.
constexpr bool BAND_MOTOR2_OMGEKEERD = false;

// ---------------------------------------------------------------------------
// Homing
// ---------------------------------------------------------------------------
constexpr float HOME_SNELHEID_SNEL_MM_S  = 10.0f;  // eerste benadering
constexpr float HOME_SNELHEID_TRAAG_MM_S = 2.0f;   // tweede, nauwkeurige benadering
constexpr float HOME_TERUGRIJ_MM         = 5.0f;   // terugrijden na eerste contact
constexpr float HOME_EXTRA_ZOEK_MM       = 50.0f;  // marge bovenop de slaglengte

// Afstand tussen het schakelpunt van S1 en positie 0. Zo is S1 op positie 0
// weer vrij en geeft 'goto 0' geen valse eindschakelaarfout.
constexpr float HOME_OFFSET_MM = 3.0f;

// ---------------------------------------------------------------------------
// Testmodus (voor de bandmotoren op de werkbank)
// ---------------------------------------------------------------------------
// TEST_NOODSTOP_UIT: negeert de 24V-detectie op GPIO35 (nog niet aangesloten).
// TEST_AUTOSTART_RUN: drivers aan en beide bandmotoren draaien na het opstarten
// meteen continu vooruit, tot 'stop'. Zet beide op false voor normaal gebruik.
constexpr bool TEST_NOODSTOP_UIT   = true;
constexpr bool TEST_AUTOSTART_RUN  = true;

// ---------------------------------------------------------------------------
// Veiligheid en communicatie
// ---------------------------------------------------------------------------
constexpr uint32_t ONTDENDER_MS = 5;       // ontdendertijd eindschakelaars
constexpr uint32_t SERIEEL_BAUD = 115200;
