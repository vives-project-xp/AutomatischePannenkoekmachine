# Onderdelen en waarom we ze gekozen hebben

Op deze pagina vertellen we per onderdeel wat het doet in de pannenkoekmachine en waarom we voor dat onderdeel gekozen hebben.
Wil je weten hoeveel we van iets gekocht hebben, wat het kostte of waar we het gehaald hebben? Kijk dan in de [aankooplijst](BOM-list/aankooplijst.xlsx). De datasheets staan in [Elektrisch schema/Datasheets](../Elektrisch%20schema/Datasheets/).

Terug naar de [hoofdpagina](../README.md).

---

## Besturing

### ESP32-WROOM-32

De ESP32 is het brein van de machine. Hij leest de schakelaars uit, stuurt de motoren en de servo aan en luistert naar commando's die je via de computer typt.

We hebben voor de ESP32 gekozen omdat hij genoeg pinnen heeft voor alles wat we willen aansluiten: vier motoren, drie eindeloopschakelaars, de AAN/UIT-schakelaar, de servo en een meting of de 24 V aan staat. Hij kan de pulsen voor de stappenmotoren ook zelf in hardware maken. Daardoor lopen de motoren vlot, terwijl de rest van het programma gewoon verder kan. Verder is hij goedkoop, kennen we hem al uit de les en heeft hij wifi aan boord, mochten we later de machine met een app willen bedienen.

[Datasheet ESP32](../Elektrisch%20schema/Datasheets/esp32-wroom-32_datasheet_en.pdf)

---

## Aandrijving

### Vier NEMA17-stappenmotoren

Alles wat beweegt in de machine, beweegt met een stappenmotor:

| Motor | Wat doet hij? |
|---|---|
| Motor 1 en 2 | Laten de trechter over de rail rijden, één aan elke kant |
| Motor 3 | Opent en sluit de trechter |
| Motor 4 | Beweegt de spatel |

Een stappenmotor draait altijd een vast aantal stappen. Zo weten we precies waar de trechter staat, zonder dat we daar een extra sensor voor nodig hebben. NEMA17 is de motor die je in bijna elke 3D-printer vindt. Hij is dus goedkoop en makkelijk te krijgen, en er bestaan veel houders en pulleys voor. Hij is ook sterk genoeg om de trechter en de spatel te verplaatsen.

Voor de rail gebruiken we twee motoren in plaats van één. De trechter hangt aan een brug over de bakplaat. Als je die maar aan één kant aandrijft, gaat hij scheef trekken. Elke motor heeft daarom ook zijn eigen eindeloopschakelaar, zodat beide kanten bij het opstarten weer netjes recht staan.

Bij elke motor hoort een kabel van 50 cm met de juiste stekker erop, zodat we hem zonder solderen op de driver kunnen aansluiten.

[Datasheet NEMA17](../Elektrisch%20schema/Datasheets/DMO00051%20NEMA17%2040mm.pdf) · Gekocht bij 123-3D: [motor](https://www.123-3d.nl/123-3D-NEMA17-stappenmotor-1-8-graden-per-stap-40-mm-lang-4-08-kg-cm-SL42S240A105-0524-i3421.html), [kabel](https://www.123-3d.nl/123-3D-Stappenmotor-kabel-4-draads-50-cm-i2208.html)

### Vier DRV8825-motordrivers

De ESP32 kan een stappenmotor niet rechtstreeks aansturen, daarvoor is de stroom te groot. De driver zit ertussen: de ESP32 zegt "zet een stap" en "welke richting", en de driver stuurt de stroom door de motor.

We kozen de DRV8825 omdat hij rechtstreeks op 24 V werkt en meer dan genoeg stroom levert voor onze motoren. Je kunt de stroom ook begrenzen, zodat de motoren niet te warm worden. Hij kan in kleine tussenstapjes draaien (microstepping). Daardoor bewegen de motoren stiller en nauwkeuriger. Ze waren goedkoop in een pakje van vier met koelblokjes erbij, en gaat er eentje kapot, dan steek je er zo een nieuwe in.

Alle vier de drivers hangen aan één gemeenschappelijke enable-draad. Met één pin kan de ESP32 dus alle motoren tegelijk uitschakelen, wat handig is voor de noodstop.

[Datasheet DRV8825](../Elektrisch%20schema/Datasheets/DRV8825%20SteppenDriver.pdf) · [Gekocht bij 123-3D](https://www.123-3d.nl/123-3D-Stepstick-DRV8825-driver-aanbieding-4-x-Stepstick-4-x-koelblokjes-i2507.html)

### GT2-riem en pulleys

De riem zet het draaien van de railmotoren om in een rechte beweging, zodat de trechter heen en weer kan rijden.

GT2-riemen worden ook in 3D-printers gebruikt en hebben amper speling. We gebruiken een riem van 9 mm breed. Die is stevig en rekt weinig uit, dus de trechter komt altijd op dezelfde plek terecht. Met een rol van 5 meter hadden we genoeg voor beide kanten van de rail. De uiteinden van de riem klemmen we vast op de wagen met een geprinte riemklem.

Op de motoren zit een pulley met 20 tanden. Aan het andere uiteinde van de rail loopt de riem rond een pulley met een lager erin, zodat hij strak kan blijven staan. Voor het flipmechanisme hebben we een grote pulley van 60 tanden die op de stang van 8 mm past. Omdat de pulley op de motor maar 20 tanden heeft, draait de stang drie keer trager dan de motor, maar wel met drie keer zoveel kracht.

Alles gekocht bij 123-3D: [riem 9 mm](https://www.123-3d.nl/123-3D-GT2-timing-belt-9-mm-5-meter-i6551.html), [pulley 20 tanden](https://www.123-3d.nl/123-3D-GT2-Pulley-hoge-resolutie-9-mm-riem-20-tanden-5-mm-as-i2305.html), [pulley met lager](https://www.123-3d.nl/123-3D-GT2-Pulley-hoge-resolutie-met-lager-9-mm-riem-5-mm-as-i2308.html), [pulley 60 tanden](https://www.123-3d.nl/123-3D-GT2-Pulley-hoge-resolutie-9-mm-riem-60-tanden-8-mm-as-i2573.html)

### Servo van DFRobot

De servo draait het flipmechanisme rond, zodat de pannenkoek omgedraaid wordt.

Een servo draait naar een vaste hoek en blijft daar staan. Voor omdraaien is dat precies wat we nodig hebben: je hoeft hem alleen te vertellen naar welke hoek hij moet. We kozen een digitale servo die op een hogere spanning werkt (tot 8,4 V). Daardoor heeft hij meer kracht, en die heeft hij nodig om de spatel met een pannenkoek erop rond te draaien.

In de code zit de servo in `servo_motor.cpp`. Hij draait de spatel bij het omdraaien 180 graden om en daarna weer terug.

[Datasheet servo](../Elektrisch%20schema/Datasheets/SERVO%20Motor%204316322.pdf) · [Gekocht bij Farnell](https://be.farnell.com/en-BE/dfrobot/ser0066/digital-servo-motor-8-4v-1-2a/dp/4457324)

---

## Voeding

### Mean Well UHP-350-24

Deze voeding zet de 230 V uit het stopcontact om naar 24 V voor de motoren.

Met 24 V kunnen de stappenmotoren sneller draaien dan met 12 V. De voeding levert 350 W, ruim genoeg voor vier motoren en de rest van de elektronica, met nog marge over. Mean Well is een betrouwbaar merk, en de voeding is beveiligd tegen kortsluiting en overbelasting. Dat vonden we belangrijk voor een machine die met netspanning werkt.

[Datasheet UHP-350-24](../Elektrisch%20schema/Datasheets/UHP-350-24%20datasheet.pdf) · [Gekocht bij Farnell](https://be.farnell.com/en-BE/mean-well/uhp-350-24/power-supply-ac-dc-24v-14-6a/dp/3002717)

### Pololu D24V10F5

Dit kleine printje maakt van de 24 V een nette 5 V voor de ESP32.

Het voordeel is dat de uitgang vast op 5 V staat. Je moet niets afstellen, dus er kan nooit per ongeluk te veel spanning op de ESP32 komen. Hij wordt ook nauwelijks warm en is klein genoeg om overal tussen te passen.

Eigenlijk hadden we een regelbare omvormer besteld, maar die kwam te laat aan. We mochten in de plaats deze van onze docent elektronica gebruiken.

[Datasheet D24V10F5](../Elektrisch%20schema/Datasheets/DV24V10F5%20isl85410-datasheet.pdf) · [Schema D24V10F5](../Elektrisch%20schema/Datasheets/DV24V10F5%20schematic%20diagram.pdf)

### XL4015

Deze omvormer voedt de servo.

Een servo trekt soms even veel stroom tegelijk. Hing hij aan dezelfde 5 V als de ESP32, dan zou die daardoor kunnen herstarten. Met een aparte omvormer heeft de servo zijn eigen voeding. De XL4015 is regelbaar, dus we kunnen hem instellen op de spanning die de servo nodig heeft. Wij hebben hem op 7,4 V gezet. Hij kan tot 5 A leveren en heeft een stroombegrenzing, zodat er niets kapot gaat als de servo vastloopt.

[Datasheet XL4015](../Elektrisch%20schema/Datasheets/XL4015%20DC-DC%20Conv.pdf) · [Gekocht bij TinyTronics](https://www.tinytronics.nl/en/power/voltage-converters/buck-%28step-down%29-converters/dc-dc-adjustable-step-down-buck-converter-xl4015-5a-with-current-limiter)

---

## Sensoren en veiligheid

### Eindeloopschakelaars

We gebruiken er drie: twee aan het begin van de rail en één bij de bovenste stand van de spatel. Bij het opstarten rijden de motoren tot tegen deze schakelaars. Zo weet de machine waar alles staat. Raakt een schakelaar op een moment dat dat niet hoort, dan stopt de machine meteen.

We hebben ze aangesloten als normaal gesloten. Dat betekent dat er altijd stroom door loopt, behalve als de schakelaar ingedrukt wordt. Breekt er een draad, dan valt die stroom ook weg en stopt de machine. Een losse kabel kan dus nooit ongemerkt blijven. Ze kosten bijna niets en zijn klein genoeg voor onze geprinte houders.

### AAN/UIT-schakelaar

Hiermee start en stop je de machine. Zet je hem op UIT, dan gaan alle motoren meteen uit. Een echte knop die je kunt vastpakken, is sneller en veiliger dan een commando moeten typen.

---

## Frame en mechanica

### Aluminium profiel 20×20

Het profiel vormt het skelet van de machine. De rail, de motoren, de trechter en de spatel hangen er allemaal aan. We gebruiken acht stukken van 1 meter.

In de gleuven van het profiel kun je moeren schuiven, zodat je overal iets kunt vastschroeven en het later nog kunt verschuiven. Dat is handig in een project waar je nog veel bijstuurt. 20×20 is sterk genoeg voor deze machine en blijft toch licht.

[Gekocht bij 123-3D](https://www.123-3d.nl/123-3D-Aluminium-profiel-2020-extrusion-lengte-1-m-123-3D-huismerk-i1373.html)

### Hoeken, moeren en schroeven

| Onderdeel | Waarvoor | Waarom |
|---|---|---|
| Geprinte hoekverbinders en hoekbeugels | Profielen haaks aan elkaar zetten | Op maat van ons frame gemaakt, en een nieuwe is snel bijgeprint. |
| Geprinte T-moeren | Houders op het profiel vastzetten | Passen precies in de gleuf van het profiel. |
| Schroeven M5 (8 en 10 mm) | Houders en hoeken vastschroeven | De juiste maat voor de T-moeren in het profiel. |
| Bouten M8 × 60 mm met moeren | Wielen van de rail vastzetten | Passen precies door de lagers, en zijn lang genoeg voor wiel en houder samen. |

De M8-bouten en -moeren die we eerst online besteld hadden, kwamen nooit aan. Daarom hebben we ze uiteindelijk in de Hubo gekocht.

Gekocht bij: [schroeven M5 × 8 mm (123-3D)](https://www.123-3d.nl/123-3D-Metaalschroef-inbus-M5x8-mm-cilinderkop-verzinkt-50-stuks-i1190.html), [bouten en moeren M8 (Hubo)](https://www.hubo.be/nl/p/mack-tapbout-met-moer-m8-60mm-verzinkt-16-stuks/209855/). De schroeven M5 × 10 mm hebben we in een winkel gehaald.

### Kogellagers 608

Deze lagers zitten in de wielen van de rail en houden de draaiende stang van het flipmechanisme vast.

Het is het lager dat je ook in skateboards vindt, dus het is goedkoop en overal te krijgen. Het gat in het midden is 8 mm. Daar past een M8-bout precies in, en de stang van het flipmechanisme ook. We nemen de afgedichte versie, zodat er geen bloem of beslag in kan komen.

[Gekocht bij Interlager](https://www.interlager.nl/608-2rs-kogellager-8x22x7-mm)

### Stalen stang van 8 mm

Dit is de as waar het flipmechanisme rond draait. Het is een massieve stalen staaf van 38 cm. Hij draait in twee lagers en de grote pulley past er precies op. Staal buigt niet door, ook niet met het gewicht van de spatel eraan.

[Gekocht bij Metaalshopper](https://www.metaalshopper.be/p/massief-blank-staal-8-mm-814840/)

---

## Bakken en doseren

### Beslagdispenser in rvs

De dispenser houdt het beslag bij en laat er telkens een portie uit lopen op de bakplaat.

Hij heeft al een knop om te doseren. Motor 3 hoeft die alleen maar in te drukken via een geprint mechanisme. Zo moesten we zelf geen klep ontwerpen die niet lekt. Rvs is veilig voor voeding en makkelijk schoon te maken. Er gaat een liter beslag in, genoeg voor een flinke stapel pannenkoeken.

[Gekocht bij bol](https://www.bol.com/be/nl/p/beslagdispenser-rvs-o13x20cm-beslag-dispenser-deeg-dispenser-batter-dispenser-doseer-giettrechter/9300000024165657/)

### Pannenkoekenmaker van 30 cm

Dit is onze bakplaat.

Hij regelt zijn eigen temperatuur. Daardoor hoeven wij niet zelf met een verwarmingselement op 230 V te werken, wat een stuk veiliger is. Door de antikleeflaag schuift de spatel makkelijk onder de pannenkoek. Bovendien was hij goedkoop.

[Gekocht bij Electro Depot](https://www.electrodepot.be/nl/pannenkoekmaker-high-one-ho-cr3.html)

---

## 3D-geprinte onderdelen

Alle houders, wielen, klemmen, de hoekverbinders, de behuizing van de voeding en het flip- en openingsmechanisme hebben we zelf ontworpen en geprint. Wat elk bestand is, lees je in de [Hardware-map](../Hardware/).

Door zelf te printen konden we elk onderdeel precies op maat maken van onze motoren, lagers en het profiel. Paste iets niet, dan hadden we een paar uur later al een nieuwe versie. Daarom zie je in de bestandsnamen soms `v2`, `v3` of `v4` staan.

We hebben alles geprint in PLA.
