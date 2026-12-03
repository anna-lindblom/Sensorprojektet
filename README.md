# Projekt Växtkollen

**En sensor i krukan säger till när blomman behöver vatten.**

| Gruppen | Roll |
|---|---|
| Anna Lindblom | Projektledare, håller tidsplanen |
| Abraham Araos | Sensor och ESP32 |
| Anton Kumlin | GUI och dashboard |
| Mirav Said | Presentation |

Länkar: [Tidsplan](Tidsplan.md) · [Loggbok](log.md)

---

## Status just nu (4 december)

| Del | Status |
|---|---|
| Idé, målgrupp och skisser | Klart |
| Sensorn kopplad till ESP32 | Klart |
| ESP32 skickar data med MQTT | Klart |
| Dashboard i Node-RED med riktiga värden | Klart |
| Mäta i krukan under flera dagar | Nästa steg |
| Räkna ut hur snabbt jorden torkar | Nästa steg |

---

## Syfte

Många glömmer att vattna sina krukväxter. Andra vattnar för ofta.

Växtkollen mäter hur fuktig jorden är och visar **hur många dagar det är kvar tills man ska vattna**. Då vattnar man i rätt tid, inte för tidigt och inte för sent.

---

## Analys av användare och kontext

**Användaren:** en person som har krukväxter hemma, inte kan så mycket om växter och lätt glömmer att vattna. Personen använder hellre mobilen än datorn.

**Kontext:** hemma. Blomman står i fönstret och användaren går förbi den flera gånger om dagen.

| Behov | Så anpassar vi designen |
|---|---|
| Kan inte så mycket om växter | Inga svåra ord. Vi visar en blomma som ser glad eller ledsen ut. |
| Glömmer att vattna | En stor siffra visar **dagar kvar**. Det syns direkt. |
| Vet inte hur mycket vatten | Vi skriver exakt: **"Ge 2 dl vatten"**. |
| Har bråttom och tittar snabbt | Färger visar läget: grönt, gult och rött. |
| Använder mobilen | Dashboarden fungerar i mobilen och anpassar sig efter skärmen. |

**Avgränsning:** vi gör det för **en** växt, en garderobsblomma, så att projektet hinner bli klart.

---

## Beskrivning av system

```
Sensor i jorden → ESP32 → wifi → MQTT → Node-RED → Dashboard
```

1. **Sensorn** mäter hur fuktig jorden är.
2. **ESP32** läser värdet och gör om det till procent, 0–100 %.
3. ESP32 skickar procenten över wifi med **MQTT**.
   - Broker: `test.mosquitto.org`
   - Topic: `mdu/vaxtkollen/jordfukt`
4. **Node-RED** tar emot värdet och visar det i **dashboarden**.

| Fil | Vad den är |
|---|---|
| [`esp32/vaxtkollen/vaxtkollen.ino`](esp32/vaxtkollen/vaxtkollen.ino) | Koden till ESP32 |
| [`node-red/vaxtkollen-flode.json`](node-red/vaxtkollen-flode.json) | Flödet att importera i Node-RED |
| [`dashboard/index.html`](dashboard/index.html) | Prototypen med påhittade värden |

**Testa själv:** skriv det här i terminalen för att se värdena från sensorn.
```
mosquitto_sub -h test.mosquitto.org -t "mdu/vaxtkollen/#" -v
```

---

## Sensor

**Capacitive Soil Moisture Sensor v2.0.** Den sticks ner i jorden och mäter fukten.

<img width="400" alt="Jordfuktsensorn vi använder" src="https://github.com/user-attachments/assets/207cf1c1-8814-446f-b506-69e5b9421487" />

| Sladd | Stift på ESP32 |
|---|---|
| Gul (AOUT) | D34 |
| Svart (GND) | GND |
| Röd (VCC) | VIN |

**Så gör vi om värdet till procent:** sensorn ger ett **högt** värde när det är torrt och ett **lågt** värde när det är blött.

| Var | Värde | Procent |
|---|---|---|
| I luften | 2900 | 0 % |
| I vatten | 1080 | 100 % |

I koden gör `map(varde, 2900, 1080, 0, 100)` om värdet till procent.

---

## Visualisering

![Dashboarden i Node-RED](node-red/bilder/dashboard.jpg)

| Del | Vad den visar |
|---|---|
| **Blomkrukan** | Jorden blir mörk när den är blöt och ljus när den är torr. Blomman hänger och gulnar när den är torr. |
| **Dagar kvar** | En stor siffra, till exempel "3". Rött "Idag" när det är dags. |
| **Status** | Grön "Lagom fuktigt", gul "Snart dags att vattna" eller röd "Dags att vattna". |
| **Linjediagram** | Hur fukten sjunker över tid. En röd streckad linje visar gränsen 30 %. |

**Gränserna vi valde:**

| Fukt | Status |
|---|---|
| 60 % eller mer | Lagom fuktigt |
| 30–59 % | Snart dags att vattna |
| Under 30 % | Dags att vattna |

### Varför den här visualiseringen ger kunskap

- **Ett tal säger lite.** "45 %" betyder inget för en nybörjare. "3 dagar kvar" förstår alla.
- **Linjediagrammet visar ett mönster.** Man ser hur snabbt jorden torkar efter en vattning. Det är kunskap man inte får av ett enda mätvärde.
- **Blomman visar känslan.** En hängande blomma förstår man utan att läsa något.

Vi tittade på [Chart.js](https://www.chartjs.org/) som inspiration. Vi valde **linjediagram** eftersom det passar data som ändras över tid. Resten av visualiseringen, alltså blomkrukan, ritade vi själva, eftersom inget färdigt diagram visade känslan av en torr blomma.

Från skiss till dashboard: [whiteboard-skisser och prototyp i loggboken](log.md).

---

## Förväntat resultat och nytta

**Resultat:** en dashboard som visar riktiga värden från blomman och räknar ut dagar kvar till vattning.

**Nytta för användaren:**
- Vattnar i rätt tid, så att blomman inte torkar ut eller dränks.
- Lär sig hur ofta just den här blomman behöver vatten.
- Behöver inte kunna något om växter.

**Det lär vi oss:** sensorer, ESP32, MQTT, Node-RED och att anpassa en design efter användaren.

---

## Nästa steg

| Datum | Vad |
|---|---|
| 7/12 | Sätta sensorn i krukan och börja mäta på riktigt |
| 7–10/12 | Mäta hur många procent jorden torkar per dag. Just nu gissar vi 9 %. |
| 11/12 | GUI klart. Vi testar att det fungerar bra i mobilen. |
| 17/12 | Slutredovisning |
