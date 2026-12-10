# Montagehandleiding

Hier lees je hoe je de pannenkoekmachine stap voor stap in elkaar zet. Bij elke stap staat wat je nodig hebt en wat je moet doen. Op de afbeelding is telkens het deel dat erbij komt **oranje** gekleurd.

> Terug naar de [hoofd-README](../../README.md) · 3D-bestanden: zie [Hardware](../../Hardware/) · Aankooplijst: zie [BOM-list](../BOM-list/)
>
> Zie je het liever bewegen? Open dan het interactieve 3D-bouwboek (`PX3_pannenkoekmachine_bouwboek.html`) in je browser.

![De volledige machine](img/stap00.jpg)

---

## Inhoud

| Stap | Onderdeel | Stap | Onderdeel |
|---|---|---|---|
| [1](#stap-1--onderframe) | Onderframe | [9](#stap-9--wagentjes-voor-de-spatel) | Wagentjes voor de spatel |
| [2](#stap-2--staanders) | Staanders | [10](#stap-10--trechterstaanders-en-kapjes) | Trechterstaanders en kapjes |
| [3](#stap-3--bovenrails) | Bovenrails | [11](#stap-11--trechter-en-opener-motor-3) | Trechter en opener (motor 3) |
| [4](#stap-4--railmotoren-motor-1-en-2) | Railmotoren (motor 1 en 2) | [12](#stap-12--spateldeel-verbinden) | Spateldeel verbinden |
| [5](#stap-5--spanrollen) | Spanrollen | [13](#stap-13--stang-en-motor-4) | Stang en motor 4 |
| [6](#stap-6--eindschakelaars-s1-en-s2) | Eindschakelaars S1 en S2 | [14](#stap-14--flipmechanisme-en-spatel) | Flipmechanisme en spatel |
| [7](#stap-7--wagentjes-voor-de-trechter) | Wagentjes voor de trechter | [15](#stap-15--voeding) | Voeding |
| [8](#stap-8--riem) | Riem | [16](#stap-16--kookplaat-en-bord) | Kookplaat en bord |

---

## Voor je begint

**Richtingen in deze handleiding**

- **Motorkant**: de kant met de twee railmotoren en de voedingsbak.
- **Spatelkant**: de andere kant, waar het bord staat.
- **Links en rechts**: gezien vanaf de motorkant. Links is de kant van motor 3 (de trechteropener).

**Gereedschap**

- Inbussleutel voor de M5-schroeven
- Inbussleutel en steeksleutel voor de M8-bouten en -moeren
- Metaalzaag of afkortzaag voor het profiel, en een vijl om de zaagranden af te werken

**Eerst printen**

Print alle onderdelen uit de map [Hardware](../../Hardware/). Bij elke stap staat welke bestanden je daarvoor nodig hebt.

**Profielen op maat zagen**

Alle profielen zijn aluminium 20×20 met sleuf 6. Koop 8 stukken van 1 m en zaag ze zo:

| Aantal | Lengte | Waarvoor | Stap |
|---|---|---|---|
| 4 | 730 mm | Onderframe (2) en bovenrails (2) | 1, 3 |
| 4 | 360 mm | Onderframe (2), dwarsprofiel boven (1), dwarsprofiel spateldeel (1) | 1, 3, 12 |
| 4 | 180 mm | Staanders van het frame | 2 |
| 2 | 250 mm | Staanders van de trechter | 10 |
| 2 | 120 mm | Dragen de trechterhouder | 11 |
| 2 | ± 140 mm | Staanders van het spateldeel | 12 |
| 2 | ± 220 mm | Verbinding spateldeel ↔ trechter | 12 |

> Staat er "±" bij, meet dan eerst na op je eigen machine voor je zaagt.

**Tip voor de hele bouw:** alle houders zitten vast met een M5-schroef en een T-moer. **Schuif de T-moeren al in de sleuf voor je het profiel in een houder steekt**, want achteraf krijg je ze er niet meer in.

---

## Stap 1 – Onderframe

![Stap 1](img/stap01.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 2 | Profiel 20×20, 730 mm | |
| 2 | Profiel 20×20, 360 mm | |
| 4 | Hoekverbinder 3-weg met voet (2 groen, 2 oranje) | [`frame_hoekverbinder_3weg_met_voet.3mf`](../../Hardware/01_Frame/frame_hoekverbinder_3weg_met_voet.3mf) |
| – | M5×8 + T-moer, één per gat | [`frame_tmoer_sleuf6.3mf`](../../Hardware/01_Frame/frame_tmoer_sleuf6.3mf) |

1. Leg de twee lange profielen evenwijdig naast elkaar.
2. Zet de twee korte profielen ertussen, één aan elk uiteinde.
3. Zet op elke hoek een hoekverbinder met voet: **groen aan de spatelkant**, **oranje aan de motorkant**. Een hoekverbinder bestaat uit een bovenstuk en een voetplaat eronder (allebei in hetzelfde `.3mf`-bestand).
4. Schuif de profielen helemaal in de hoekverbinders, zodat de uiteinden verborgen zitten. Onderaan is de hoekverbinder volledig dicht.

---

## Stap 2 – Staanders

![Stap 2](img/stap02.jpg)

| Aantal | Onderdeel |
|---|---|
| 4 | Profiel 20×20, 180 mm |

1. Zet in elke hoekverbinder een staander rechtop.
2. Kijk of ze mooi recht staan voor je de schroeven vastdraait.

---

## Stap 3 – Bovenrails

![Stap 3](img/stap03.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 2 | Profiel 20×20, 730 mm (rail) | |
| 1 | Profiel 20×20, 360 mm | |
| 4 | Hoekbeugel | [`frame_hoekbeugel_groot.3mf`](../../Hardware/01_Frame/frame_hoekbeugel_groot.3mf) |
| – | M5×8 + T-moer | [`frame_tmoer_sleuf6.3mf`](../../Hardware/01_Frame/frame_tmoer_sleuf6.3mf) |

1. Leg de twee rails bovenop de staanders.
2. Zet aan de motorkant bovenaan het dwarsprofiel tussen de rails.
3. Zet elke rail vast met een hoekbeugel onder de rail.

> Over de rails rijden straks de wagentjes, dus houd de bovenkant en de zijkanten vrij van schroefkoppen.

---

## Stap 4 – Railmotoren (motor 1 en 2)

![Stap 4](img/stap04.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 2 | Motorhouder | [`rail_motorhouder_lang.stl`](../../Hardware/02_Rail/rail_motorhouder_lang.stl) |
| 2 | NEMA17-stappenmotor | |
| 2 | GT2-pulley 20 tanden (5 mm as) | |

1. Schroef aan de motorkant een motorhouder op het uiteinde van elke rail.
2. Zet de NEMA17 in de houder, met de as naar boven.
3. Zet een pulley van 20 tanden op elke as. Hij moet op dezelfde hoogte zitten als de sleuven van de rail, want daar loopt straks de riem.

---

## Stap 5 – Spanrollen

![Stap 5](img/stap05.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 2 | Pulleyhouder | [`rail_pulley_houder.stl`](../../Hardware/02_Rail/rail_pulley_houder.stl) |
| 2 | GT2-pulley 20 tanden met lager | |

1. Schroef aan de spatelkant een pulleyhouder op het uiteinde van elke rail.
2. Zet de pulley met lager erin. Daar loopt de riem straks omheen.

---

## Stap 6 – Eindschakelaars S1 en S2

![Stap 6](img/stap06.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 2 | Eindschakelaarhouder | [`rail_eindschakelaar_houder.3mf`](../../Hardware/02_Rail/rail_eindschakelaar_houder.3mf) |
| 2 | Eindeloopschakelaar | |

1. Beide schakelaars komen op de **linker rail**.
2. Zet elke houder vast met een M5-bout.
3. **S1** zit aan de motorkant. Daar rijdt de machine naartoe bij het opstarten, zodat hij weet waar nul is.
4. **S2** zit op het andere uiteinde van dezelfde rail.
5. Sluit de schakelaars aan als **NC** (normaal gesloten). Zo merkt de machine het ook als een draad losschiet.

---

## Stap 7 – Wagentjes voor de trechter

![Stap 7](img/stap07.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 6 | V-wiel | [`rail_wiel_vslot_d24.3mf`](../../Hardware/02_Rail/rail_wiel_vslot_d24.3mf) |
| 6 | Kogellager 608-2RS | |
| 6 | Bout M8×60 + moer | |
| 2 | Riemklemplaat | [`rail_riemklem_wagen_v3.stl`](../../Hardware/02_Rail/rail_riemklem_wagen_v3.stl) |
| 2 | Profielhouder | [`rail_lagerhouder_profiel.stl`](../../Hardware/02_Rail/rail_lagerhouder_profiel.stl) |

1. Druk een 608-lager in elk wiel.
2. Een wagentje heeft drie wielen. Klem ze met M8×60-bouten tussen de profielhouder (**binnenkant**) en de riemklemplaat (**buitenkant**). Het blok waar de staander in komt, wijst naar binnen: het zit naast de rail, niet erboven.
3. Zet het wagentje op de rail: twee wielen boven, één onder.
4. Het onderste wiel zit in een langwerpig gat. Duw het omhoog tot alle wielen goed tegen de rail zitten en draai het dan vast.
5. Doe hetzelfde op de andere rail.

> Het wagentje moet zonder speling, maar toch vlot over de hele rail rollen. Test dat nu, zolang er nog niets op staat.

---

## Stap 8 – Riem

![Stap 8](img/stap08.jpg)

| Aantal | Onderdeel |
|---|---|
| 2 | GT2-riem 9 mm, ± 1,7 m per rail |
| 4 | Riemklem |

1. Leg de riem in de sleuven van de rail.
2. Leg hem rond de pulley van de motor en rond de spanrol.
3. Klem beide uiteinden vast op het trechterwagentje met de riemklemmen.
4. Trek de riem strak voor je de tweede klem vastzet, en doe daarna hetzelfde op de andere rail.

---

## Stap 9 – Wagentjes voor de spatel

![Stap 9](img/stap09.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 6 | V-wiel | [`rail_wiel_vslot_d24.3mf`](../../Hardware/02_Rail/rail_wiel_vslot_d24.3mf) |
| 8 | Kogellager 608-2RS (6 voor de wielen, 2 voor de stang) | |
| 6 | Bout M8×60 + moer | |
| 2 | Riemklemplaat | [`rail_riemklem_wagen_v3.stl`](../../Hardware/02_Rail/rail_riemklem_wagen_v3.stl) |
| 2 | Lagerhouder stang | [`spatel_lagerhouder_stang_v3.stl`](../../Hardware/04_Spatel_en_flipmechanisme/spatel_lagerhouder_stang_v3.stl) |

1. Bouw nog twee wagentjes, net zoals in stap 7.
2. Gebruik aan de binnenkant nu een **lagerhouder voor de stang** in plaats van een profielhouder, ook met het blok naar binnen.
3. Druk in elke lagerhouder ook een 608-lager. Daar draait straks de stang in.
4. Zet ze op de rails, aan de spatelkant van de trechterwagentjes.

---

## Stap 10 – Trechterstaanders en kapjes

![Stap 10](img/stap10.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 2 | Profiel 20×20, 250 mm | |
| 2 | Trechter-pootklem (blauw kapje) | [`trechter_poot_klem_2x.stl`](../../Hardware/03_Trechter/trechter_poot_klem_2x.stl) |

1. Steek in de profielhouder van elk trechterwagentje een staander.
2. Zet bovenop elke staander een blauw kapje.

---

## Stap 11 – Trechter en opener (motor 3)

![Stap 11](img/stap11.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 1 | Trechterhouder ring | [`trechter_houder_ring.stl`](../../Hardware/03_Trechter/trechter_houder_ring.stl) |
| 2 | Profiel 20×20, 120 mm | |
| 1 | Rvs-doseertrechter 1 L | |
| 1 | Openerbak + 2 spoelschijfjes | [`trechter_opener_frame.stl`](../../Hardware/03_Trechter/trechter_opener_frame.stl) |
| 1 | NEMA17-stappenmotor (motor 3) | |
| 1 | Touw | |

1. Schuif een kort profiel in elk blauw kapje en in de trechterhouder. Zo hangt de ring tussen de twee staanders.
2. Zet de dispenser in de ring.
3. Het **handvat wijst naar de motorkant** en valt in het houdertje van de ring.
4. Klem de witte openerbak aan de linkerkant op het korte profiel, tussen het blauwe kapje en de ring. De bak steekt uit naar de motorkant.
5. Leg motor 3 in de bak met de **as naar buiten** (naar de motorkant) en zet de twee spoelschijfjes op de as.
6. Leid het touw van de spoel naar het katrolletje op het uiteinde van de hendel, boven het handvat. Als motor 3 draait, trekt het touw de hendel en loopt er beslag uit.

---

## Stap 12 – Spateldeel verbinden

![Stap 12](img/stap12.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 2 | Profiel 20×20, ± 140 mm | |
| 1 | Profiel 20×20, 360 mm | |
| 2 | Profiel 20×20, ± 220 mm | |
| 4 | Hoekbeugel | [`frame_hoekbeugel_groot.3mf`](../../Hardware/01_Frame/frame_hoekbeugel_groot.3mf) |
| 1 | Eindeloopschakelaar + houder | |

1. Steek in elke lagerhouder van de spatelwagentjes een staander.
2. Verbind de twee staanders bovenaan met het dwarsprofiel van 360 mm.
3. Verbind elke staander met de trechterstaander via een horizontaal profiel en twee hoekbeugels. Zo rijden de trechter en de spatel altijd samen.
4. Zet onder het dwarsprofiel de eindschakelaar voor de bovenste stand van de spatel.

---

## Stap 13 – Stang en motor 4

![Stap 13](img/stap13.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 1 | Stalen staaf Ø8 mm, 380 mm | |
| 1 | GT2-pulley 60 tanden (8 mm as) | |
| 1 | Motorhouder stang | [`spatel_motorhouder_stang_v2.3mf`](../../Hardware/04_Spatel_en_flipmechanisme/spatel_motorhouder_stang_v2.3mf) |
| 1 | NEMA17-stappenmotor (motor 4) | |
| 1 | GT2-pulley 20 tanden (5 mm as) | |
| 1 | Gesloten GT2-riem | |

1. Schuif de stalen stang door de lagers van de twee lagerhouders.
2. Zet de pulley van 60 tanden op de stang.
3. Hang motor 4 in zijn houder onder het dwarsprofiel en zet de pulley van 20 tanden op de as.
4. Leg de riem rond beide pulleys.

> Door de pulleys van 20 en 60 tanden draait de stang drie keer trager dan de motor, maar met drie keer meer kracht.

---

## Stap 14 – Flipmechanisme en spatel

![Stap 14](img/stap14.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 1 | Flipmechanisme (klem + behuizing) | [`spatel_flipmechanisme_v4.3mf`](../../Hardware/04_Spatel_en_flipmechanisme/spatel_flipmechanisme_v4.3mf) |
| 1 | Servo DFRobot SER0066 | |
| 1 | Spatel (rvs, met gaatjes) | |
| 1 | Contragewichtplaat | [`spatel_contragewicht_plaat.stl`](../../Hardware/04_Spatel_en_flipmechanisme/spatel_contragewicht_plaat.stl) |
| 1 | Contragewicht (zwarte balk) | |

1. Klem het flipmechanisme in het midden op de stang.
2. Zet de servo aan het uiteinde. Die draait straks de spatel om.
3. Schroef de spatel op de servo.
4. Zet de contragewichtplaat aan de andere kant van de stang en schroef de zwarte balk erop. Zo heeft motor 4 minder kracht nodig om de spatel op te tillen.

---

## Stap 15 – Voeding

![Stap 15](img/stap15.jpg)

| Aantal | Onderdeel | Bestand |
|---|---|---|
| 1 | Voeding Mean Well UHP-350-24 | |
| 2 | Voedinghouder | [`voeding_houder.stl`](../../Hardware/05_Voeding/voeding_houder.stl) |
| 1 | Voedingsbak | [`voeding_behuizing_doos.stl`](../../Hardware/05_Voeding/voeding_behuizing_doos.stl) |
| 1 | Deksel | [`voeding_behuizing_deksel.stl`](../../Hardware/05_Voeding/voeding_behuizing_deksel.stl) |
| 1 | AAN/UIT-schakelaar | |

1. Hang de voedingsbak onder het bovenste dwarsprofiel aan de motorkant. Het profiel valt in de haak bovenaan de bak en de lip komt tegen de buitenkant van het profiel.
2. Zet de AAN/UIT-schakelaar in het gat vooraan in de bak.
3. Zet de voeding recht onder de bak, op het onderste dwarsprofiel. Zet hem vast met de twee voedinghouders.
4. Bedraad alles volgens het [elektrisch schema](../../Elektrisch%20schema/) en zet daarna het deksel op de bak.

> ⚠️ Werk nooit aan de bedrading terwijl de stekker in het stopcontact zit. Lees eerst het deel [Veiligheid](../../README.md#veiligheid) in de hoofd-README.

---

## Stap 16 – Kookplaat en bord

![Stap 16](img/stap16.jpg)

| Aantal | Onderdeel |
|---|---|
| 1 | Crêpemaker CosyLife CL-CR3 |
| 1 | Pannenkoekstopper |
| 1 | Bord |

1. Zet de kookplaat in het midden onder de rails.
2. Zet de stopper aan de motorkant op de rand van de plaat. Hij houdt de pannenkoek tegen als de spatel eronder schuift.
3. Zet het bord aan de spatelkant.

---

## Klaar

![De afgewerkte machine](img/stap17.jpg)

Loop dit nog even na voor je de machine aanzet:

- Rollen alle wagentjes vlot over de hele rail?
- Staan de riemen strak?
- Draait de stang vrij rond, zonder dat de spatel ergens tegen komt?
- Zit alle bedrading weg van de kookplaat en van de bewegende delen?

Hoe de machine werkt en hoe je hem bedient, staat in de [hoofd-README](../../README.md).
