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
