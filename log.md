# Logg för Växtkollen

Här skriver vi vad vi har gjort i projektet, dag för dag.

## 30 november 2026: Brainstorm av dashboard på tavla

Här gjorde vi enkla och tydliga skisser genom att rita på whiteboard.

Våra första skisser

![De första idéerna](dashboard/bilder/bild1.jpeg)

Mer fördjupad

![Andra idéer](dashboard/bilder/bild2.jpeg)

Tydligare idée av visualiseringen

![Våran huvud ide](dashboard/bilder/bild3.jpeg)

## 1 december 2026: Prototyp på dashboarden

Idag gjorde vi en prototyp på hur dashboarden ska se ut på en dator skärm.

### Det här ska dashboarden visa

- **En blomkruka med vår garderobsblomma.** Procenten i krukan visar hur fuktig jorden är.
- **Jorden byter färg.** Mörk jord är blöt och ljus jord är torr.
- **Blomman ändrar sig.** När jorden torkar hänger bladen och blir gula.
- **Dagar kvar till vattning.** En stor siffra visar hur många dagar det är kvar tills man ska vattna.
- **En status.** Det står "Lagom fuktigt", "Snart dags att vattna" eller "Dags att vattna".
- **Ett diagram över 7 dagar.** Det visar hur fukten sjunker från dagen man vattnade.

### Så här ser den ut

Dag 0: vi har precis vattnat med 2 dl.

![Dashboarden dag 0](dashboard/bilder/dag0.png)

Dag 4: jorden börjar bli torr.

![Dashboarden dag 4](dashboard/bilder/dag4.png)

Dag 7: nu är det dags att vattna.

![Dashboarden dag 7](dashboard/bilder/dag7.png)

### Gränserna vi valde

| Fukt i jorden | Vad dashboarden säger |
|---|---|
| 60 % eller mer | Lagom fuktigt |
| 30 till 59 % | Snart dags att vattna |
| Under 30 % | Dags att vattna |

### Bra att veta

- Siffrorna är påhittade just nu. Vi har räknat med att jorden torkar cirka 9 % per dag.
- När sensorn är kopplad kommer riktiga värden via MQTT till Node-RED.
- Sedan kan vi ändra gränserna om de inte passar blomman.

### Testa själv

Dashboarden består av två filer:

- `dashboard/index.html`: innehållet och koden som ritar blomman och diagrammet.
- `dashboard/css/style.css`: utseendet, alltså färger, storlekar och avstånd.

 Öppna mappen i VS Code och välj **Open with Live Server**. Dra i reglaget längst ner för att se dag 0 till dag 7.

### Nästa steg

- Koppla jordfuktsensorn till NodeMCU.
- Skicka värdet med MQTT.
- Bygga dashboarden i Node-RED.

## 1 december 2026 (kväll): sensorn fungerar och dashboarden visar riktiga värden

Idag kopplade vi in jordfuktsensorn och fick dashboarden att visa riktiga värden.

### Det här använde vi

- ESP32 Dev Module (från Plusivo-kitet)
- Capacitive Soil Moisture Sensor v2.0
- Kopplingsdäck och tre sladdar

### Så kopplade vi

ESP32 sitter med USB nedåt. De vänstra stiften sitter i kolumn b, rad 10 till 24.

| Sladd från sensorn | Hål | Stift på ESP32 |
|---|---|---|
| Gul (AOUT) | a13 | D34 |
| Svart (GND) | a23 | GND |
| Röd (VCC) | a24 | VIN |

Sensorn har en egen liten spänningsregulator. Därför kan den få ström från VIN.

### Vi mätte sensorn

| Var sensorn var | Värde | Fukt |
|---|---|---|
| I luften | cirka 2900 | 0 % |
| I vatten | cirka 1080 | 100 % |

Sensorn ger högt värde när det är torrt och lågt värde när det är blött. Koden gör om värdet till procent med `map()`.

### Så går datan

1. ESP32 läser sensorn och räknar ut procent.
2. ESP32 skickar procenten med MQTT var 5:e sekund.
3. Broker: `test.mosquitto.org`. Topic: `mdu/vaxtkollen/jordfukt`.
4. Dashboarden (`dashboard/live.html`) lyssnar på samma topic och uppdaterar krukan, dagarna kvar och diagrammet.

Vi testade också i terminalen:

```
mosquitto_sub -h test.mosquitto.org -t "mdu/vaxtkollen/#" -v
```

### Filer

- `esp32/vaxtkollen/vaxtkollen.ino`: koden till ESP32. Fyll i eget wifi innan uppladdning.
- `dashboard/live.html`: dashboarden med riktiga värden.

### Problem vi löste

- Vi trodde att kortet var en NodeMCU, men det var en ESP32. Vi bytte board manager till esp32 och använde stift D34.
- ESP32 är så brett att det bara finns fria hål på vänster sida. Därför satte vi alla sladdar där.
- Serial Monitor visade konstiga tecken. Den stod på 9600 baud men skulle stå på 115200.
- Det stod "På" och "Av" i Serial Monitor. Det gamla blinkprogrammet låg kvar, eftersom vi bara hade tryckt på bocken och inte laddat upp.

### Nästa steg

- Sätta sensorn i krukan och se hur mycket fukten sjunker per dag.
- Ändra 9 % per dag om blomman torkar snabbare eller långsammare.
- Bygga samma dashboard i Node-RED.


## Onsdag 2 december - hemarbete
- Uppdaterat och strukturerat om README.md med aktuell information och bilder inför presentationen på fredag.
- Lagt in länk till loggboken.
