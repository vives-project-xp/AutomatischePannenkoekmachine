# Architectuur – Automatische pannenkoekmachine

Dit document toont in grote lijnen hoe de machine in elkaar zit. Voor de details kun je terecht in het [elektrisch schema](../../Elektrisch%20schema/Elektrisch%20Schema.png) en de map [`Software/`](../../Software).

---

## 1. Overzicht

| Deelsysteem | Taak | Aangedreven door |
|---|---|---|
| **Rail** | Rijdt de trechter over de bakplaat | 2 stappenmotoren |
| **Trechter** | Giet het beslag | 1 stappenmotor |
| **Spatel** | Schuift onder de pannenkoek | 1 stappenmotor |
| **Flipmechanisme** | Draait de pannenkoek om | Servo |

Een ESP32 stuurt alles aan.

---

## 2. Hardware

```mermaid
flowchart LR
    NET["230 V"] --> PSU["Voeding 24 V"]
    PSU --> BUCK["D24V10F5<br/>step-down 5 V"]
    BUCK --> ESP["ESP32"]
    PSU --> DRV["4 × DRV8825"]
    ESP --> DRV
    DRV --> MOT["4 stappenmotoren<br/>rail, trechter, spatel"]
    PSU --> BUCK6["XL4015<br/>regelbare step-down 7.4 V"]
    BUCK6 --> SERVO["Servo<br/>flipmechanisme"]
    ESP --> SERVO
    SW["Eindeloopschakelaars<br/>+ AAN/UIT"] --> ESP
```

---

## 3. Software

De code bestaat uit een paar modules. Elke module regelt één deel van de machine.

| Module | Wat doet het? |
|---|---|
| `main.cpp` | Start alles op en luistert naar de AAN/UIT-schakelaar. |
| `config.h` | Alle pinnen en instellingen op één plek. |
| `safety` | Eindeloopschakelaars, noodstop en drivers aan/uit. |
| `band_home` | De volledige bakcyclus: rail, gieten, bakken, omdraaien en naar het bord. |
| `trechter_motor` | Opent en sluit de trechter. |
| `spatel_motor` | Spatel omhoog tot de eindeloopschakelaar, zakken tot op de kookplaat en optillen. |
| `servo_motor` | Draait de spatel om. |

De code wacht nooit met `delay()`. Zo kan de machine altijd meteen reageren op een noodstop.

---

## 4. Werking

```mermaid
flowchart LR
    A["Trechter naar<br/>startpositie"] --> B["Beslag gieten"]
    B --> C["Eerste kant<br/>bakken"]
    C --> D["Omdraaien"]
    D --> E["Tweede kant<br/>bakken"]
    E --> F["Op bord<br/>schuiven"]
    F --> A
```

---

## 5. Veiligheid

- **Eindeloopschakelaars als noodstop:** wordt een schakelaar geraakt op een moment dat dat niet hoort, dan stopt alles meteen.
- **NC-aansluiting:** een gebroken draad wordt gezien als "geraakt", dus ook dan stopt de machine.
- **Eén enable-lijn:** alle motordrivers gaan in één keer uit.
