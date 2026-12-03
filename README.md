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

## 📑 Inhoud

1. [Hoe werkt de machine?](#hoe-werkt-de-machine)
2. [Opbouw](#opbouw)
3. [Veiligheid](#veiligheid)
4. [Mappenstructuur](#mappenstructuur)
5. [Elektronica](#elektronica)
6. [Software](#software)
7. [Onderdelen printen](#onderdelen-printen)
8. [Monteren](#monteren)
9. [Benodigdheden](#benodigdheden)
10. [Team](#team)

---

## Hoe werkt de machine?

Boven de bakplaat hangt een trechter met beslag. Die trechter rijdt over een rail van de ene bakpositie naar de andere. Zo bakt één pannenkoek:

1. **Beslag gieten.** De trechter rijdt naar een bakpositie en gaat daar even open. Er loopt een vaste hoeveelheid beslag op de bakplaat.
2. **Omdraaien.** Als de eerste kant goed gebakken is, schuift de spatel onder de pannenkoek en draait het flipmechanisme hem om.
3. **Afnemen.** Is de andere kant ook klaar, dan schuift de spatel de pannenkoek van de plaat op een bord.

Daarna rijdt de trechter terug naar zijn startpositie, en kan de volgende pannenkoek beginnen.

>  Wil je de machine in 3D bekijken? Download [PX3_pannenkoekmachine_3D.html](Media/visuele%20representatie/PX3_pannenkoekmachine_3D.html) en open het in je browser.

---

## Opbouw

| Onderdeel | Wat doet het? | Hoe wordt het aangedreven? |
|---|---|---|
| **Frame** | Het skelet van de machine, gemaakt van aluminium profiel 20×20 (B-type, sleuf 6). | – |
| **Rail** | Hierover rijdt de trechter heen en weer boven de bakplaat. | 2 stappenmotoren (motor 1 en 2) met een GT2-riem |
| **Trechter** | Een rvs-beslagdispenser van Ø 13 cm die het beslag doseert. | Stappenmotor (motor 3) die de trechter opent en sluit |
| **Spatel** | Schuift onder de pannenkoek. | Stappenmotor (motor 4) |
| **Flipmechanisme** | Draait de pannenkoek om met een draaiende Ø8-stang op kogellagers. | Servo DS3218MG |
| **Elektronica** | Een ESP32 stuurt alles aan via vier stappenmotordrivers. | – |
| **Bakplaat** | Een gewone pannenkoekenmaker van 30 cm. | Eigen verwarming |

De 3D-bestanden van elk onderdeel vind je in [`Hardware/`](Hardware/README.md).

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
virtual_automatische_pannenkoekenmachine/
├── Documentation/
│   ├── BOM-list/                          Bestellijst (Excel)
│   └── ESP32_stappenmotor_aansturing.md   Onze eerste motortest met ESP32 + DRV8825
├── Elektrisch schema/
│   ├── Elektrisch Schema.drawio           Bronbestand (draw.io)
│   ├── Elektrisch Schema.png              Afbeelding van het schema
│   └── Datasheets/                        Datasheets van de componenten
├── Hardware/                              Alle 3D-bestanden om te printen (zie README.md)
│   ├── README.md                          Uitleg bij elk bestand
│   ├── 01_Frame/
│   ├── 02_Rail/
│   ├── 03_Trechter/
│   ├── 04_Spatel_en_flipmechanisme/
│   └── 05_Voeding/
├── Media/
│   ├── Poster/                            Poster en projectcanvas
│   └── visuele representatie/             3D-model van de machine (HTML, open in je browser)
└── Software/                              Code voor de ESP32 (PlatformIO)
    ├── platformio.ini
    ├── include/                           Headers en config.h met alle instellingen
    └── src/                               Broncode
```

---

## Elektronica

Het volledige schema vind je in [Elektrisch Schema.png](Elektrisch%20schema/Elektrisch%20Schema.png) (bronbestand: [Elektrisch Schema.drawio](Elektrisch%20schema/Elektrisch%20Schema.drawio)). De datasheets van alle componenten staan in [`Elektrisch schema/Datasheets/`](Elektrisch%20schema/Datasheets).

<details>
<summary><b>Schema bekijken</b></summary>

![Elektrisch schema](Elektrisch%20schema/Elektrisch%20Schema.png)

</details>

**Voeding**

- **Mean Well UHP-350-24** zet 230 V om naar 24 V voor de stappenmotoren.
- **Pololu D24V10F5** maakt daar 5 V van voor de ESP32.
- **XL4015** levert de spanning voor de servo.

**Aansturing**

- Een **ESP32-WROOM-32** is het brein van de machine.
- Vier **DRV8825**-drivers sturen de stappenmotoren aan. Ze delen één enable-lijn, zodat we ze allemaal tegelijk aan of uit kunnen zetten.
- Stel de stroomlimiet van elke driver in op een VREF van ongeveer **0,60 V** (1,2 A per fase). Hoe je dat meet, staat in [ESP32_stappenmotor_aansturing.md](Documentation/ESP32_stappenmotor_aansturing.md#4-stroomlimiet-instellen).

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

De code is een **PlatformIO**-project in de map [`Software/`](Software).

### Code op de ESP32 zetten

1. Installeer [Visual Studio Code](https://code.visualstudio.com/) en de extensie **PlatformIO IDE**.
2. Open de map `Software/` in VS Code.
3. Kijk in [`platformio.ini`](Software/platformio.ini) of de COM-poort klopt (standaard `COM4`).
4. Klik op **Build** en daarna op **Upload**.
5. Open de **Serial Monitor** op 115200 baud om mee te kijken.

PlatformIO installeert zelf de bibliotheek [FastAccelStepper](https://github.com/gin66/FastAccelStepper). Die zorgt dat de motoren vlot lopen zonder dat de rest van het programma moet wachten.

### Wat zit waar?

| Bestand | Wat doet het? |
|---|---|
| [`config.h`](Software/include/config.h) | Alle pinnen, snelheden, wachttijden en draairichtingen. Wil je iets aanpassen, doe het hier. |
| [`main.cpp`](Software/src/main.cpp) | Start alles op en luistert naar de AAN/UIT-schakelaar en de seriële commando's. |
| [`safety.cpp`](Software/src/safety.cpp) | De veiligheid: eindeloopschakelaars, noodstop en het aan- en uitzetten van de drivers. |
| [`band_home.cpp`](Software/src/band_home.cpp) | Laat de trechter over de rail rijden: naar de start, naar positie 1 en 2, en terug. |
| [`trechter_motor.cpp`](Software/src/trechter_motor.cpp) | Opent de trechter, wacht even en sluit hem weer. |
| [`spatel_motor.cpp`](Software/src/spatel_motor.cpp) | Zet de spatel in zijn startpositie tegen de eindeloopschakelaar. |
| [`band_axis.cpp`](Software/src/band_axis.cpp), [`trechter.cpp`](Software/src/trechter.cpp) | Oudere testcode die niet meer gebruikt wordt. |

### Bedienen

- **Starten:** zet de AAN/UIT-schakelaar op AAN. Stond hij al op AAN toen de ESP32 opstartte, zet hem dan eerst even op UIT.
- **Stoppen:** zet de schakelaar op UIT. Alles staat meteen stil.

Via de Serial Monitor kun je ook commando's typen:

| Commando | Wat gebeurt er? |
|---|---|
| `status` | Toont hoe alle schakelaars, motoren en drivers ervoor staan. |
| `stop` | Zet de rail en de spatel meteen stil. |
| `reset` | Heft de noodstop op, zodat je opnieuw kunt starten. |

### Testinstellingen

In [`config.h`](Software/include/config.h) staan instellingen die we tijdens het testen gebruiken. Zet ze op `false` als de machine echt moet bakken.

| Instelling | Wat doet het? |
|---|---|
| `TEST_ALLEEN_SPATEL` | Alleen de spatel beweegt. De rail en de trechter blijven stil. |
| `TEST_NOODSTOP_UIT` | De 24 V-detectie wordt genegeerd. |

---

## Onderdelen printen

Alle 3D-bestanden staan in [`Hardware/`](Hardware), verdeeld in een map per deelsysteem van de machine:

| Map | Inhoud |
|---|---|
| [`01_Frame`](Hardware/01_Frame) | Verbindingsstukken voor het aluminium profiel |
| [`02_Rail`](Hardware/02_Rail) | Aandrijving, wielen en eindschakelaars van de rail |
| [`03_Trechter`](Hardware/03_Trechter) | Ophanging en openingsmechanisme van de trechter |
| [`04_Spatel_en_flipmechanisme`](Hardware/04_Spatel_en_flipmechanisme) | Spatel, draaiende stang en flipmechanisme |
| [`05_Voeding`](Hardware/05_Voeding) | Behuizing en houder voor de voeding |

Wat elk bestand precies is, lees je in de [README van de Hardware-map](Hardware/README.md).

Wij printen alles zo:

- **Materiaal:** PETG. Dat is sterker dan PLA en kan beter tegen de warmte van de bakplaat.
- **Wanden:** minstens 4.
- **Infill:** 30 tot 40 %.
- **Op het bed:** leg gaten en openingen naar boven, dan heb je geen support nodig.

---

## Monteren

1. **Frame:** zet de profielen in elkaar met de hoekverbinders en hoekbeugels uit [`01_Frame`](Hardware/01_Frame).
2. **Houders vastzetten:** gebruik M5×8-schroeven met T-moeren. Schuif de T-moeren al in de sleuf voor je het profiel in een houder steekt, achteraf lukt dat niet meer.
3. **Wielen:** druk een 608-kogellager in elk wiel uit [`02_Rail`](Hardware/02_Rail) en zet het vast met een M8-bout, een afstandsbusje en een borgmoer.
4. **Onderste wiel:** dat zit in een langwerpig gat. Duw het omhoog tot alle wielen goed tegen het profiel zitten en draai het dan vast.
5. **Riem:** leg de GT2-riem over de pulleys en klem hem vast met de riemklem.
6. **Eindeloopschakelaars:** monteer er twee aan de startkant van de rail en één bij de bovenste stand van de spatel. Sluit ze aan als NC (zie [Veiligheid](#veiligheid)).

---

## Benodigdheden

| Onderdeel | Waarvoor |
|---|---|
| Aluminium profiel 20×20, B-type, sleuf 6 | Frame |
| Hoekverbinders 20, B-type, sleuf 6 | Profielen haaks verbinden |
| 608-2RS-kogellagers | Wielen en draaiende stang |
| Ø8-stang | As van het flipmechanisme |
| 4 × NEMA17-stappenmotor | Rail (2), trechter en spatel |
| 4 × DRV8825-driver | Stappenmotoren aansturen |
| Servo DS3218MG | Flipmechanisme |
| GT2-riem en pulleys | Trechter over de rail bewegen |
| M8-bouten, borgmoeren en afstandsbusjes | Wielen |
| M5×8-schroeven en T-moeren (sleuf 6) | Houders op het profiel |
| M3-schroeven | Motoren en riemklemmen |
| ESP32-WROOM-32 | Besturing |
| Mean Well UHP-350-24 | 24 V-voeding |
| Pololu D24V10F5 en XL4015 | 5 V voor de ESP32 en voeding voor de servo |
| Eindeloopschakelaars | Startpositie en noodstop |
| AAN/UIT-schakelaar | Machine starten en stoppen |
| Rvs-beslagdispenser Ø 13 cm | Trechter |
| Pannenkoekenmaker 30 cm | Bakplaat |

De volledige lijst met aantallen en prijzen staat in de [bestellijst](Documentation/BOM-list/Bestellijst_pannenkoekmachine.xlsx).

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
      <sub>Game &amp; Entertainment Technology · 2de jaar</sub><br><br>
      <a href="https://github.com/Brent69420809"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/HengdaLin">
        <img src="https://github.com/HengdaLin.png?size=120" width="100" alt="Hengda Lin"><br>
        <b>Hengda Lin</b>
      </a><br>
      <sub>Network &amp; System Administration · 2de jaar</sub><br><br>
      <a href="https://github.com/HengdaLin"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/LarsYse">
        <img src="https://github.com/LarsYse.png?size=120" width="100" alt="Lars Ysebaert"><br>
        <b>Lars Ysebaert</b>
      </a><br>
      <sub>Game &amp; Entertainment Technology · 2de jaar</sub><br><br>
      <a href="https://github.com/LarsYse"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/maurocarlier">
        <img src="https://github.com/maurocarlier.png?size=120" width="100" alt="Mauro Carlier"><br>
        <b>Mauro Carlier</b>
      </a><br>
      <sub>Game &amp; Entertainment Technology · 3de jaar</sub><br><br>
      <a href="https://github.com/maurocarlier"><img src="https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white" alt="GitHub"></a>
    </td>
  </tr>
</table>

**Product owner:** Pedro Calleeuw
