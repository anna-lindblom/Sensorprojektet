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

## 3 december 2026: dashboarden i Node-RED

Idag installerade vi Node-RED och byggde vår dashboard där. Nu visar Node-RED samma blomkruka som i vår prototyp, men med riktiga värden från sensorn.

### Så installerade vi

```
brew install node
npm install -g --unsafe-perm node-red
node-red
```

Sedan öppnade vi `http://127.0.0.1:1880` och installerade `@flowfuse/node-red-dashboard` via **Manage palette**.

### Flödet

![Flödet i Node-RED](node-red/bilder/flode.jpg)

Flödet har tre noder:

| Nod | Vad den gör |
|---|---|
| **Sensorn** (mqtt in) | Lyssnar på `mdu/vaxtkollen/jordfukt` hos `test.mosquitto.org`. |
| **Vår dashboard** (template) | Ritar blomkrukan, dagar kvar, statusen och diagrammet. |
| **Visa värdet** (debug) | Visar värdet i debug-fönstret så att vi ser att data kommer in. |

I template-noden ligger vår egen kod: HTML för utseendet och JavaScript som räknar ut dagar kvar och färger.

### Så ser den ut

Dashboarden finns på `http://127.0.0.1:1880/dashboard`.

![Dashboarden i Node-RED](node-red/bilder/dashboard.jpg)

På bilden låg sensorn i luften. Därför visar den 0 %, blomman hänger och det står "Dags att vattna".

### Testa själv

1. Starta Node-RED med `node-red` i terminalen.
2. Importera `node-red/vaxtkollen-flode.json` via **≡ → Import**.
3. Klicka på **Deploy**.
4. Öppna `http://127.0.0.1:1880/dashboard`.

ESP32 måste ha ström och vara kopplad till wifi. Arduino IDE behöver inte vara öppet.

### Problem vi löste

- `npm` fanns inte. Vi installerade Node.js med `brew install node`.
- Den första versionen använde färdiga mätare, men de såg inte ut som vår skiss. Vi bytte till en template med vår egen kod.
- Dashboarden syntes bara till hälften. Template-noden hade storleken 12 x 1. Vi ändrade den till **auto**.

### Nästa steg

- Visa allt på statuspresentationen fredag 4/12.
- Sätta sensorn i krukan och mäta i några dagar.
- Byta ut "9 % per dag" mot det riktiga värdet.

## 8 december 2026: sensorn i garderobsblomman

Abraham och Anton satte sensorn i garderobsblomman i skolan och mätte riktiga värden.

### Vad vi gjorde

1. Stack ner sensorn i jorden, upp till den vita linjen.
2. Läste av värdet i Serial Monitor.
3. Vattnade med 2 dl och läste av igen efter några minuter.

### Våra mätningar

| När | Värde | Fukt |
|---|---|---|
| I luften | cirka 2900 | 0 % |
| I jorden före vattning | cirka 1200 | 93 % |
| I jorden efter 2 dl vatten | cirka 1040 | 100 % |

### Vad vi lärde oss

- Blomman hade inte vattnats på länge, men sensorn visade ändå 93 %. Jorden längre ner höll kvar mycket fukt.
- När vi vattnade gick värdet ner från 1200 till 1040. Sensorn reagerar alltså på vatten.
- Luft och ett glas vatten är inte samma sak som jord. Därför bytte vi `blot` till värdet från nyvattnad jord:

```cpp
int torr = 2900;   // värdet i luft
int blot = 1040;   // värdet i nyvattnad jord
```

- Vi lade till att Serial Monitor visar både värdet och procenten:

```cpp
Serial.print("Värde: ");
Serial.print(varde);
Serial.print("   Skickade: ");
Serial.print(procent);
Serial.println(" %");
```

### Hur ofta vi mäter

Vi testade med `delay(2500);`, alltså en mätning var 2,5 sekund. Då syns det snabbt i dashboarden när man vattnar.

```cpp
delay(2500);   // mät var 2,5 sekund
```

### Nästa steg

- Låta sensorn sitta kvar och se hur värdet stiger när jorden torkar.
- När jorden känns helt torr byter vi `torr` till det värdet.
- Räkna ut hur många procent jorden torkar per dag och byta ut gissningen 9 %.

## 10 december 2026

Jobbade vidare med presentationen på fredag 11/12

Samtal med gruppmedlemmar.

Fördelade jobbet mellan gruppmedlemmar.

Kollade hur det fungerar med Node-RED.

Kollade vilka delar man behöver för en behållare för att skydda sensorn.

## 11 december 2026 Presentation

Presenterade vår chart.md

Fick lite feedback

## 14 december 2026

Beställde in material

Byggde vårt skydd för sensorn

Jobbade med presentationen som är på torsdag

## 15 december 2026

Kopplade mikrokontrollen till sensorn

Fick värden från sensorn över WiFi

Fördelade områden av presentationen mellan gruppmedlemmar
