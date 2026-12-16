<div align="center">

# De automatische pannenkoekmachine

**Een machine die helemaal zelf pannenkoeken bakt: beslag gieten, omdraaien en op een bord leggen.**

Groepsproject **PX3** · Elektronica-ICT · VIVES Hogeschool

![ESP32](https://img.shields.io/badge/ESP32-WROOM--32-E7352C?logo=espressif&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Arduino-F5822A?logo=platformio&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![3D-print](https://img.shields.io/badge/3D--print-PLA-2E7D32)

<img src="Media/Poster/Poster_versie2.png" alt="Projectposter" width="700">

</div>

---

## Hoe werkt de machine?

Boven de bakplaat hangt een trechter met beslag. Die trechter rijdt over een rail van de ene bakpositie naar de andere. Zo bakt één pannenkoek:

1. **Beslag gieten.** De trechter rijdt naar een bakpositie en gaat daar even open. Er loopt een vaste hoeveelheid beslag op de bakplaat.
2. **Omdraaien.** Als de eerste kant goed gebakken is, schuift de spatel onder de pannenkoek en draait het flipmechanisme hem om.
3. **Afnemen.** Is de andere kant ook klaar, dan schuift de spatel de pannenkoek van de plaat op een bord.

Daarna rijdt de trechter terug naar zijn startpositie, en kan de volgende pannenkoek beginnen.

>  Wil je de machine in 3D bekijken? Download [PX3_pannenkoekmachine_bouwboek.html](Media/visuele%20representatie/PX3_pannenkoekmachine_bouwboek.html) en open het in je browser.
>
> Wil je de machine aan het werk zien? Bekijk de [video op YouTube](https://www.youtube.com/watch?v=KGCvV5IQVws).

---

## Opbouw

| Onderdeel | Wat doet het? | Hoe wordt het aangedreven? |
|---|---|---|
| **Frame** | Het skelet van de machine, gemaakt van aluminium profiel 20×20 (B-type, sleuf 6). | – |
| **Rail** | Hierover rijdt de trechter heen en weer boven de bakplaat. | 2 stappenmotoren (motor 1 en 2) met een GT2-riem |
| **Trechter** | Een rvs-beslagdispenser van Ø 13 cm die het beslag doseert. | Stappenmotor (motor 3) die de trechter opent en sluit |
| **Spatel** | Schuift onder de pannenkoek. | Stappenmotor (motor 4) |
| **Flipmechanisme** | Draait de pannenkoek om met een draaiende Ø8-stang op kogellagers. | Servo (DFRobot SER0066) |
| **Elektronica** | Een ESP32 stuurt alles aan via vier stappenmotordrivers. | – |
| **Bakplaat** | Een crêpemaker (CosyLife CL-CR3). | Eigen verwarming |

De 3D-bestanden van elk onderdeel vind je in [`Hardware/`](Hardware/).

---

## Veiligheid

We werken met **eindeloopschakelaars** aan het einde van de rail en bij de spatel. Die hebben twee taken:

- **Startpositie bepalen.** Bij het opstarten rijdt de trechter tot tegen de schakelaar. Zo weet de machine altijd waar hij staat.
- **Noodstop.** Raakt de trechter de eindeloopschakelaar op een moment dat dat niet hoort, dan stopt de machine meteen alle motoren.

De schakelaars zijn aangesloten als **NC** (normaal gesloten). Breekt er een draad of schiet er een stekker los, dan ziet de machine dat ook als "geraakt" en stopt hij. Een kabelbreuk kan dus nooit ongemerkt blijven.

Daarnaast zetten we met de AAN/UIT-schakelaar alle motordrivers in één keer uit.

> [!WARNING]
> Sluit nooit 24 V rechtstreeks aan op de ESP32, en verander geen bedrading terwijl de voeding aan staat.

---

## Mappenstructuur

```text
AutomatischePannenkoekmachine/
├── Documentation/
│   ├── Architecture/                      Architectuurdocument
│   ├── BOM-list/                          Aankooplijst (Excel)
│   └── README.md                          Waarom we deze componenten kozen
├── Elektrisch schema/
│   ├── Elektrisch Schema.drawio           Bronbestand (draw.io)
│   ├── Elektrisch Schema.png              Afbeelding van het schema
│   └── Datasheets/                        Datasheets van de componenten
├── Hardware/                              Alle 3D-bestanden om te printen (zie OVERZICHT.md)
│   ├── OVERZICHT.md                       Uitleg bij elk bestand
│   ├── Montage README.md                  Stap voor stap de machine bouwen
│   ├── img/                               Afbeeldingen bij de montagehandleiding
│   ├── 01_Frame/
│   ├── 02_Rail/
│   ├── 03_Trechter/
│   ├── 04_Spatel_en_flipmechanisme/
│   └── 05_Voeding/
├── Media/
│   ├── Poster/                            Poster en projectcanvas
│   ├── Presentatie/                       Eindpresentatie (PowerPoint)
│   ├── Video/                             Video van de werkende machine
│   └── visuele representatie/             Bouwboek en 3D-model (HTML, open in je browser)
└── Software/                              Code voor de ESP32 (PlatformIO)
    ├── platformio.ini
    ├── include/                           Headers en config.h met alle instellingen
    └── src/                               Broncode
```

---

## Elektronica

<details open>
<summary><b>Elektrisch schema</b></summary>

![Elektrisch schema](Elektrisch%20schema/Elektrisch%20Schema.png)

</details>

**Voeding**

- **Mean Well UHP-350-24** zet 230 V om naar 24 V voor de stappenmotoren.
- **Pololu D24V10F5** maakt daar 5 V van voor de ESP32.
- Een regelbare **XL4015**-step-down, ingesteld op 7,4 V, voedt de servo.

**Aansturing**

- Een **ESP32-WROOM-32** is het brein van de machine.
- Vier **DRV8825**-drivers sturen de stappenmotoren aan. Ze delen één enable-lijn, zodat we ze allemaal tegelijk aan of uit kunnen zetten.
- Stel de stroomlimiet van elke driver in op een VREF van ongeveer **0,60 V** (1,2 A per fase). Meet die spanning met een multimeter tussen het potentiometertje op de driver en GND, en draai aan het potentiometertje tot je ongeveer 0,60 V ziet. Doe dit terwijl de 24 V aan staat, maar zonder dat de motor beweegt.

### Pinout

| GPIO | Waarvoor |
|---|---|
| 18 / 19 | STEP / DIR, motor 1 (rail) |
| 25 / 26 | STEP / DIR, motor 2 (rail) |
| 27 / 14 | STEP / DIR, motor 3 (trechter) |
| 23 / 22 | STEP / DIR, motor 4 (spatel) |
| 13 | Enable van alle drivers (actief laag) |
| 16 | Eindeloopschakelaar S1, rail |
| 17 | Eindeloopschakelaar S2, rail |
| 21 | Eindeloopschakelaar spatel |
| 33 | AAN/UIT-schakelaar |
| 32 | Servo (flipmechanisme) |
| 35 | 24 V-detectie |

Laat GPIO 0, 2, 5, 12, 15 en 6 tot 11 vrij. Die heeft de ESP32 zelf nodig bij het opstarten.

---

## Software

De code is een **PlatformIO**-project in de map [`Software/`](Software/).

### Code op de ESP32 zetten

1. Installeer [Visual Studio Code](https://code.visualstudio.com/) en de extensie **PlatformIO IDE**.
2. Open de map `Software/` in VS Code.
3. Kijk in [`platformio.ini`](Software/platformio.ini) of de COM-poort klopt (standaard `COM4`).
4. Klik op **Build** en daarna op **Upload**.
5. Open de **Serial Monitor** op 115200 baud om mee te kijken.

PlatformIO installeert zelf de bibliotheek [FastAccelStepper](https://github.com/gin66/FastAccelStepper). Die zorgt dat de motoren vlot lopen zonder dat de rest van het programma moet wachten.

### Zo loopt de code

Zet je de AAN/UIT-schakelaar van UIT naar AAN, dan doorloopt de machine één keer de volledige cyclus:

1. **Spatel omhoog:** de spatel draait omhoog tot zijn eindeloopschakelaar.
2. **Homen:** de rail rijdt naar startpositie 1 (eindeloopschakelaar S2, rechts).
3. **Gieten:** de trechter giet een pannenkoek op positie 2 en daarna op positie 1.
4. **Bakken:** elke pannenkoek bakt 1 minuut en 10 seconden (`BAND_BAKTIJD_MS`).
5. **Omdraaien:** de spatel zakt tot op de kookplaat, de band schuift hem onder de pannenkoek, de spatel gaat een stukje omhoog en de servo draait hem om. Dat gebeurt voor beide pannenkoeken.
6. **Op het bord:** de tweede kant bakt even lang. Daarna haalt de spatel beide pannenkoeken op en flipt ze bij startpositie 2 in het bord. Dan stopt het programma.

De hoofdlus wacht nooit met `delay()`. Elke module onthoudt zelf in welke stap ze zit, zodat de machine altijd meteen kan reageren op een noodstop of de AAN/UIT-schakelaar.

### Wat zit waar?

| Bestand | Wat doet het? |
|---|---|
| [`config.h`](Software/include/config.h) | Alle pinnen, snelheden, wachttijden en draairichtingen. Wil je iets aanpassen, doe het hier. |
| [`main.cpp`](Software/src/main.cpp) | Start alles op, luistert naar de AAN/UIT-schakelaar en de seriële commando's. |
| [`band_home.cpp`](Software/src/band_home.cpp) | De volledige bakcyclus: rail, gieten, bakken, omdraaien en naar het bord. |
| [`trechter_motor.cpp`](Software/src/trechter_motor.cpp) | Motor 3: opent de trechter, wacht even en sluit hem weer. |
| [`spatel_motor.cpp`](Software/src/spatel_motor.cpp) | Motor 4: spatel omhoog tot de eindeloopschakelaar, zakken tot op de kookplaat en optillen. |
| [`servo_motor.cpp`](Software/src/servo_motor.cpp) | De servo die de spatel omdraait, ook traag zonder te blokkeren. |
| [`safety.cpp`](Software/src/safety.cpp) | De veiligheid: eindeloopschakelaars, noodstop en het aan- en uitzetten van de drivers. |
| [`band_axis.cpp`](Software/src/band_axis.cpp), [`trechter.cpp`](Software/src/trechter.cpp) | Oudere testcode die niet meer gebruikt wordt. |

### Bedienen

- **Starten:** zet de AAN/UIT-schakelaar op AAN. Stond hij al op AAN toen de ESP32 opstartte, zet hem dan eerst even op UIT.
- **Stoppen:** zet de schakelaar op UIT. Alles staat meteen stil en de drivers gaan uit.

Via de Serial Monitor kun je ook commando's typen:

| Commando | Wat gebeurt er? |
|---|---|
| `status` | Toont hoe alle schakelaars, motoren en drivers ervoor staan. |
| `stop` | Zet de rail en de spatel meteen stil. |
| `reset` | Heft de noodstop op, zodat je opnieuw kunt starten. |

### Belangrijkste instellingen

Deze staan allemaal in [`config.h`](Software/include/config.h).

| Instelling | Nu | Wat doet het? |
|---|---|---|
| `BAND_BAKTIJD_MS` | 70000 | Baktijd per kant (1 min 10 s). |
| `BAND_AANTAL_FLIPS` | 2 | Aantal pannenkoeken dat omgedraaid wordt. |
| `BAND_OPHALEN` | `true` | Pannenkoeken na het bakken naar het bord brengen. |
| `TEST_ALLEEN_SPATEL` | `false` | Op `true` beweegt alleen de spatel, om te testen. |
| `TEST_NOODSTOP_UIT` | `true` | De 24 V-detectie wordt genegeerd. Zet op `false` zodra de noodstop aangesloten is. |

---

## Onderdelen printen

Alle 3D-bestanden staan in [`Hardware/`](Hardware/), verdeeld in een map per deelsysteem van de machine:

| Map | Inhoud |
|---|---|
| [`01_Frame`](Hardware/01_Frame/) | Verbindingsstukken voor het aluminium profiel |
| [`02_Rail`](Hardware/02_Rail/) | Aandrijving, wielen en eindschakelaars van de rail |
| [`03_Trechter`](Hardware/03_Trechter/) | Ophanging en openingsmechanisme van de trechter |
| [`04_Spatel_en_flipmechanisme`](Hardware/04_Spatel_en_flipmechanisme/) | Spatel, draaiende stang en flipmechanisme |
| [`05_Voeding`](Hardware/05_Voeding/) | Behuizing en houder voor de voeding |

---

## Monteren

1. **Frame:** zet de profielen in elkaar met de hoekverbinders en hoekbeugels uit [`01_Frame`](Hardware/01_Frame/).
2. **Houders vastzetten:** gebruik M5×8-schroeven met T-moeren. Schuif de T-moeren al in de sleuf voor je het profiel in een houder steekt, achteraf lukt dat niet meer.
3. **Wielen:** druk een 608-kogellager in elk wiel uit [`02_Rail`](Hardware/02_Rail/) en zet het vast met een M8×60-bout en een moer.
4. **Onderste wiel:** dat zit in een langwerpig gat. Duw het omhoog tot alle wielen goed tegen het profiel zitten en draai het dan vast.
5. **Riem:** leg de GT2-riem (9 mm breed) over de pulleys en klem hem vast met de riemklem.
6. **Eindeloopschakelaars:** monteer er twee aan de startkant van de rail en één bij de bovenste stand van de spatel. Sluit ze aan als NC (zie [Veiligheid](#veiligheid)).

---

## Benodigdheden

| Aantal | Onderdeel | Waarvoor |
|---|---|---|
| 8 | Aluminium profiel 20×20, 1 m | Frame |
| 14 | Kogellager 608-2RS (8×22×7 mm) | Wielen en draaiende stang |
| 1 | Stalen staaf Ø8 mm, 380 mm | As van het flipmechanisme |
| 4 | NEMA17-stappenmotor (40 mm) + kabel | Rail (2), trechter en spatel |
| 4 | DRV8825-driver met koelblokje | Stappenmotoren aansturen |
| 1 | Servo DFRobot SER0066 | Flipmechanisme |
| 1 | GT2-riem 9 mm, 5 m | Trechter over de rail bewegen |
| 3 | GT2-pulley 20 tanden (5 mm as) | Op de motoren |
| 2 | GT2-pulley 20 tanden met lager | Keerpunt van de riem |
| 1 | GT2-pulley 60 tanden (8 mm as) | Op de draaiende stang |
| 16 | Bout + moer M8×60 | Wielen |
| ± 100 | Inbusschroef M5×8 en M5×10 | Houders op het profiel (met geprinte T-moeren) |
| 1 | ESP32-WROOM-32 | Besturing |
| 1 | Mean Well UHP-350-24 | 24 V-voeding |
| 1 | Pololu D24V10F5 | 5 V voor de ESP32 |
| 1 | XL4015-step-down (regelbaar) | 7,4 V voor de servo |
| 3 | Eindeloopschakelaar | Startpositie en noodstop |
| 1 | AAN/UIT-schakelaar | Machine starten en stoppen |
| 1 | Rvs-doseertrechter 1 L (Ø 13 cm) | Trechter |
| 1 | Crêpemaker CosyLife CL-CR3 | Bakplaat |

De volledige lijst met winkels, prijzen en links staat in de [aankooplijst](Documentation/BOM-list/aankooplijst.xlsx).

---

## Problemen en mogelijke oplossingen

### De pannenkoek landt niet terug op de spatel

Het omdraaien lukt, maar de draaias zit in het midden van de spatel. Als de servo draait, vliegt de pannenkoek naar de zijkant en landt hij niet meer mooi in het midden. Daardoor valt hij van de spatel wanneer die hem daarna wil oppakken om op het bord te leggen.

| Oplossing | Hoe? | Extra motor | Kost |
|---|---|---|---|
| **Spatel naast de as** | Hang de spatel naast de draaias in plaats van erop. Bij het omdraaien valt de pannenkoek aan de andere kant van de as, net onder de plek waar de spatel dan staat. Zo kan hij hem meteen weer oppakken. | Nee | Laag |
| **Tweede rail op de rail** | Het spateldeel kan ook zijwaarts bewegen en de pannenkoek oppikken waar hij geland is. | Ja | Hoog |
| **Dichtklappende bakplaat** | Een tweede warme plaat bakt de bovenkant, zodat omdraaien niet meer nodig is. | Ja | Hoog |

**Ons plan:** de spatel naast de as hangen (een idee van onze leerkracht), omdat dat geen extra motor nodig heeft. De twee andere oplossingen passen niet in ons budget.

### Het beslag is niet altijd even dik

Hoeveel beslag er op de plaat komt, regelen we met de tijd dat de trechter openstaat (`TRECHTER_M_WACHT_MS` in `config.h`). Maar dik beslag loopt minder uit dan dun beslag, dus bij dezelfde tijd is de pannenkoek niet altijd even groot. Bij het testen merkten we dat we goed moeten opletten dat de pannenkoekenmix altijd ongeveer hetzelfde is.

### Vertraging bij de start

Het duurde een paar weken voor alles besteld en geleverd was. Zonder onderdelen konden we niet bouwen of testen, dus het project liep in het begin wat vertraging op.

---

## Team

Wij zijn studenten Elektronica-ICT aan VIVES Hogeschool.

<table>
  <tr>
    <td align="center" width="25%">
      <a href="https://github.com/Brent69420809">
        <img src="https://github.com/Brent69420809.png?size=120" width="100" alt="Brent Vileyn"><br>
        <b>Brent Vileyn</b>
      </a><br>
      <sub>Game &amp; Entertainment Technology · 2de jaar</sub><br>
      <b><sub>3D-onderdelen · 3D-model</sub></b><br><br>
      <a href="https://github.com/Brent69420809"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/HengdaLin">
        <img src="https://github.com/HengdaLin.png?size=120" width="100" alt="Hengda Lin"><br>
        <b>Hengda Lin</b>
      </a><br>
      <sub>Network &amp; System Administration · 2de jaar</sub><br>
      <b><sub>Solderen · elektrisch schema</sub></b><br><br>
      <a href="https://github.com/HengdaLin"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/LarsYse">
        <img src="https://github.com/LarsYse.png?size=120" width="100" alt="Lars Ysebaert"><br>
        <b>Lars Ysebaert</b>
      </a><br>
      <sub>Game &amp; Entertainment Technology · 2de jaar</sub><br>
      <b><sub>3D-onderdelen · documentatie</sub></b><br><br>
      <a href="https://github.com/LarsYse"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/maurocarlier">
        <img src="https://github.com/maurocarlier.png?size=120" width="100" alt="Mauro Carlier"><br>
        <b>Mauro Carlier</b>
      </a><br>
      <sub>Game &amp; Entertainment Technology · 3de jaar</sub><br>
      <b><sub>Software · Scrum</sub></b><br><br>
      <a href="https://github.com/maurocarlier"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
  </tr>
</table>

### Wie deed wat?

| Wie | Taken |
|---|---|
| **Brent Vileyn** | 3D-onderdelen, vooral het **trechtermechanisme** · de **visuele representatie** (interactief 3D-model) |
| **Hengda Lin** | **Solderen** van de elektronica · het **elektrisch schema** |
| **Lars Ysebaert** | 3D-onderdelen, vooral het **spatelmechanisme** · **README**, **documentatie** en **presentatie** |
| **Mauro Carlier** | **Software** voor de ESP32 · de **poster** · mee de hardware aansluiten · **Scrum** opvolgen |

De kleinere 3D-onderdelen (houders, hoeken en klemmen) hebben Brent en Lars onder elkaar verdeeld.

**Product owner:** Pedro Calleeuw
