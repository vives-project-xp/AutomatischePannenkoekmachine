# Architectuur – Automatische pannenkoekmachine

Dit document legt uit hoe de machine in grote lijnen in elkaar zit: uit welke blokken ze bestaat, hoe die blokken met elkaar praten en waarom we bepaalde keuzes gemaakt hebben. Details zoals de bedrading per draad of de code per regel vind je in het [elektrisch schema](../../Elektrisch%20schema/Elektrisch%20Schema.png) en in de map [`Software/`](../../Software).

---

## 1. Overzicht

De machine bestaat uit vier mechanische deelsystemen die door één ESP32 worden aangestuurd.

| Deelsysteem | Taak | Actuator | Sensor |
|---|---|---|---|
| **Rail** | Rijdt de trechter van de startpositie naar de bakposities en terug | 2 × NEMA17 (motor 1 en 2), GT2-riem | Eindeloopschakelaars S1 en S2 |
| **Trechter** | Giet een vaste hoeveelheid beslag op de bakplaat | NEMA17 (motor 3) | – (tijdgestuurd) |
| **Spatel** | Schuift onder de pannenkoek | NEMA17 (motor 4) | Eindeloopschakelaar spatel |
| **Flipmechanisme** | Draait de pannenkoek om | Servo DS3218MG | – |

---

## 2. Blokschema hardware

```mermaid
flowchart LR
    NET["230 V AC<br/>(L1, N, PE)"] --> F1["Zekering F1"]
    F1 --> PSU["Mean Well UHP-350-24<br/>24 V DC"]

    PSU -->|24 V| BUCK5["Pololu D24V10F5<br/>24 V → 5 V"]
    PSU -->|24 V| BUCKS["XL4015<br/>24 V → servo"]
    PSU -->|24 V VMOT| DRV

    BUCK5 -->|5 V| ESP["ESP32-WROOM-32"]
    BUCKS --> SERVO["Servo DS3218MG<br/>flipmechanisme"]

    subgraph DRV["4 × DRV8825"]
        D1["Driver 1"]
        D2["Driver 2"]
        D3["Driver 3"]
        D4["Driver 4"]
    end

    ESP -->|STEP/DIR| D1 --> M1["Motor 1<br/>rail"]
    ESP -->|STEP/DIR| D2 --> M2["Motor 2<br/>rail"]
    ESP -->|STEP/DIR| D3 --> M3["Motor 3<br/>trechter"]
    ESP -->|STEP/DIR| D4 --> M4["Motor 4<br/>spatel"]
    ESP -->|EN, gedeeld| DRV
    ESP -->|PWM| SERVO

    S1["Eindeloop S1"] -->|NC| ESP
    S2["Eindeloop S2"] -->|NC| ESP
    SS["Eindeloop spatel"] -->|NC| ESP
    SW["AAN/UIT-schakelaar"] --> ESP
```

### Voeding

| Spanning | Bron | Verbruikers |
|---|---|---|
| 24 V | UHP-350-24 | Vier DRV8825-drivers (VMOT) |
| 5 V | D24V10F5 | ESP32 |
| Servospanning | XL4015 | Servo DS3218MG |
| 3,3 V | ESP32 | RESET en SLEEP van de drivers |

### Pinout

| GPIO | Functie | Richting |
|---|---|---|
| 18 / 19 | STEP / DIR motor 1 (rail) | uit |
| 25 / 26 | STEP / DIR motor 2 (rail) | uit |
| 27 / 14 | STEP / DIR motor 3 (trechter) | uit |
| 23 / 22 | STEP / DIR motor 4 (spatel) | uit |
| 13 | EN van alle drivers (actief laag) | uit |
| 32 | Servo PWM | uit |
| 16 | Eindeloopschakelaar S1 | in (pull-up) |
| 17 | Eindeloopschakelaar S2 | in (pull-up) |
| 21 | Eindeloopschakelaar spatel | in (pull-up) |
| 33 | AAN/UIT-schakelaar | in (pull-up) |
| 35 | 24 V-detectie | in |

---

## 3. Software-architectuur

De firmware draait op de ESP32 met het Arduino-framework en is opgebouwd uit losse modules. Elke module beheert één deel van de machine en heeft een eigen `update()`-functie.

```mermaid
flowchart TD
    MAIN["main.cpp<br/>opstarten, hoofdlus,<br/>AAN/UIT, seriële commando's"]
    CFG["config.h<br/>pinnen en instellingen"]
    SAF["safety<br/>eindeloopschakelaars,<br/>noodstop, EN-lijn"]
    BAND["band_home<br/>cyclus van de rail"]
    TRE["trechter_motor<br/>trechter open/dicht"]
    SPA["spatel_motor<br/>spatel naar startpositie"]
    FAS["FastAccelStepper<br/>(bibliotheek)"]

    MAIN --> SAF
    MAIN --> BAND
    MAIN --> SPA
    MAIN --> TRE
    BAND -->|start op positie 1 en 2| TRE
    BAND --> SAF
    TRE --> SAF
    SPA --> SAF
    BAND --> FAS
    TRE --> FAS
    SPA --> FAS
    CFG -.-> MAIN
    CFG -.-> SAF
    CFG -.-> BAND
    CFG -.-> TRE
    CFG -.-> SPA
```

| Module | Verantwoordelijkheid |
|---|---|
| `config.h` | Eén centrale plek voor alle pinnen, snelheden, wachttijden en draairichtingen. |
| `main.cpp` | Start alles op, roept elke doorgang van de hoofdlus de `update()` van elke module aan, reageert op de AAN/UIT-schakelaar en verwerkt seriële commando's (`status`, `stop`, `reset`). |
| `safety` | Leest en ontdendert de eindeloopschakelaars, bewaakt de 24 V voor de noodstop, en is de enige module die de gezamenlijke EN-lijn van de drivers schakelt. |
| `band_home` | Toestandsmachine van de rail: naar de startpositie, naar positie 1 en 2, terug. Vraagt op elke positie aan `trechter_motor` om beslag te gieten. |
| `trechter_motor` | Opent de trechter, wacht en sluit hem weer, met exact hetzelfde aantal stappen heen en terug. |
| `spatel_motor` | Draait de spatel omhoog tot zijn eindeloopschakelaar: dat is de startpositie. |

### Hoofdlus

De hoofdlus blokkeert nooit. Er staat nergens een `delay()`: elke module onthoudt zelf in welke fase ze zit en sinds wanneer, en kijkt bij elke doorgang of ze naar de volgende fase mag.

```mermaid
flowchart LR
    A["Safety::update()"] --> B["verwerkSchakelaar()"]
    B --> C["band.update()"]
    C --> D["TrechterMotor::update()"]
    D --> E["SpatelMotor::update()"]
    E --> F["leesSerieel()"]
    F --> A
```

De stappulsen zelf worden door de bibliotheek **FastAccelStepper** in hardware gemaakt (via de timers van de ESP32). Daardoor lopen de motoren vlot door, ook terwijl de hoofdlus andere dingen doet.

---

## 4. Werking

### Railcyclus

De rail volgt deze toestandsmachine (`band_home.cpp`). De cyclus start opnieuw één minuut na het begin van de vorige.

```mermaid
stateDiagram-v2
    [*] --> UIT
    UIT --> ZOEKT: schakelaar AAN
    ZOEKT --> WACHT_START: eindeloopschakelaar geraakt
    WACHT_START --> WEG_1: na 3 s
    WEG_1 --> WACHT_1: positie 1 bereikt,<br/>trechter giet
    WACHT_1 --> WEG_2: trechter dicht<br/>en min. 5 s gewacht
    WEG_2 --> WACHT_2: positie 2 bereikt,<br/>trechter giet
    WACHT_2 --> TERUG: trechter dicht<br/>en min. 5 s gewacht
    TERUG --> KLAAR: eindeloopschakelaar geraakt
    KLAAR --> ZOEKT: 60 s na start cyclus

    ZOEKT --> FOUT: time-out
    WEG_1 --> FOUT: schakelaar onverwacht geraakt
    WEG_2 --> FOUT: schakelaar onverwacht geraakt
    TERUG --> FOUT: time-out
    FOUT --> UIT: schakelaar UIT
```

### Trechter

```mermaid
stateDiagram-v2
    [*] --> UIT
    UIT --> OPEN: start() vanuit de rail
    OPEN --> WACHT: motor staat stil (0,5 s)
    WACHT --> DICHT: na 3 s
    DICHT --> KLAAR: motor staat stil (0,5 s)
```

### Volledige bakcyclus

Zo verloopt het bakken van één pannenkoek van begin tot einde. De servo voor het flipmechanisme zit nog niet in de software.

```mermaid
sequenceDiagram
    participant R as Rail + trechter
    participant P as Bakplaat
    participant S as Spatel
    participant F as Flipmechanisme

    R->>R: Naar startpositie (eindeloopschakelaar)
    R->>P: Naar bakpositie en beslag gieten
    R->>R: Terug naar startpositie
    Note over P: Eerste kant bakt
    S->>P: Onder de pannenkoek schuiven
    F->>P: Pannenkoek omdraaien
    Note over P: Tweede kant bakt
    S->>P: Pannenkoek van de plaat op een bord schuiven
    S->>S: Terug naar startpositie (eindeloopschakelaar)
```

---

## 5. Veiligheid

Veiligheid zit op drie niveaus.

```mermaid
flowchart TD
    E["Eindeloopschakelaar<br/>onverwacht geraakt<br/>of kabel los"] --> STOP
    T["Time-out:<br/>schakelaar niet bereikt"] --> STOP
    V["24 V valt weg"] --> LOCK["Vergrendeling<br/>(reset nodig)"]
    LOCK --> STOP
    U["AAN/UIT-schakelaar UIT"] --> STOP
    STOP["Alle motoren meteen stil<br/>+ drivers uit (EN hoog)"]
```

1. **Eindeloopschakelaars als noodstop.** Raakt de trechter een eindeloopschakelaar op een moment dat dat niet hoort, dan stopt alles meteen. Ook als de schakelaar binnen de maximale tijd niet bereikt wordt, gaat de machine in fout.
2. **Bedrading als NC.** Alle eindeloopschakelaars zijn normaal gesloten naar GND, met een interne pull-up op de ESP32. Een gebroken draad geeft daardoor hetzelfde signaal als een ingedrukte schakelaar, en de machine stopt.
3. **Gezamenlijke EN-lijn.** Eén pin (GPIO13) zet alle vier de drivers tegelijk aan of uit. Bij het opstarten blijft die lijn hoog, zodat geen enkele motor ongewild beweegt. Alleen de module `safety` mag de lijn schakelen.

Valt de 24 V weg, dan vergrendelt de software. Opnieuw starten kan pas na het commando `reset`, en alleen als de 24 V terug is.

---

## 6. Ontwerpkeuzes

| Keuze | Waarom |
|---|---|
| **ESP32** | Genoeg pinnen voor vier motoren, een servo en vier schakelaars. Hardwaretimers voor nette stappulsen, en goedkoop. |
| **DRV8825** | Kan rechtstreeks op 24 V werken, stroomlimiet instelbaar met één potmeter, en wordt aangestuurd met maar twee pinnen (STEP en DIR). |
| **NEMA17-stappenmotoren** | Nauwkeurig positioneren zonder encoder; samen met de eindeloopschakelaars weet de machine altijd waar ze staat. |
| **Twee motoren op de rail** | Eén motor aan elke kant houdt de trechter recht en voorkomt dat hij scheef trekt. |
| **Eindeloopschakelaars als NC** | Een kabelbreuk wordt meteen opgemerkt in plaats van ongezien te blijven. |
| **Niet-blokkerende software** | De machine kan altijd reageren op een noodstop of de AAN/UIT-schakelaar, ook terwijl de motoren draaien. |
| **Eén centrale `config.h`** | Afstellen (snelheid, wachttijd, draairichting) gebeurt op één plek, zonder dat je door de code moet zoeken. |
| **Aluminium profiel 20×20** | Stevig, makkelijk aan te passen, en de geprinte onderdelen klemmen er met T-moeren op vast. |
| **PETG voor geprinte onderdelen** | Sterker en beter bestand tegen warmte van de bakplaat dan PLA. |
