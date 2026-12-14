# Slutredovisning Växtkollen
Vi kommer här att presentera slutresultatet av vårat grupprojekt, Växtkollen.

## Agenda
- Användare och kontext
- Designanpassningar
- Förväntad kunskap
- Avgränsningar
- Bygg Växtkollen steg för steg

## Analys av användare och kontext
### Användare
- Har krukväxter hemma men kan inte så mycket om växter
- Vet att växten behöver vatten men glömmer att vattna
- Vet inte hur mycket eller hur ofta
- Använder hellre mobilen, eftersom den är mer lättillgänglig

### Kontext
- Växten står i fönstret hemma
- Användaren går förbi den varje dag
- Det syns inte när jorden börjar bli torr
- Det märks först när växten redan har vissnat

### Designanpassning

| Användarens behov | Så anpassar vi designen |
|---|---|
| Vet inte hur mycket vatten | Exakt mängd, "Ge 2 dl vatten" |
| Vet inte hur ofta och glömmer | En stor siffra visar antal dagar kvar till vattning |
| Kan inte så mycket om växter | Enkelt språk. Visualisering av växten som ser glad eller ledsen ut. |
| Tittar snabbt | Färgerna grönt, gult och rött visar läget |

- Störst designanpassning kring osäkerheten
- Minskar kognitiv belastning

### Förväntad kunskap

| DIKW | I Växtkollen |
|---|---|
| Data | Sensorn ger värdet 1200 |
| Information | "45 %, 3 dagar kvar" |
| Kunskap | "Min växt behöver vatten ungefär var 6:e dag" |

- Kunskap i stunden
- Historik, följa ett mönster
- Komma ihåg att vattna, dashboarden fortsätter påminna

### Avgränsningar
- En sorts växt, garderobsblomma
- Samma vattenmängd varje gång

## Bygg Växtkollen steg för steg

```
Sensor i jorden → ESP32 → wifi → MQTT → Node-RED → Dashboard
```

### 0. Det här behöver du
Allt material finns i [BOM.md](BOM.md).
Program: [Arduino IDE](https://www.arduino.cc/en/software) och [Node.js](https://nodejs.org).

### 1. Koppla sensorn
Sätt ESP32 i kopplingsdäcket och koppla sensorns tre sladdar.

| Sladd från sensorn | Stift på ESP32 |
|---|---|
| 🟡 Gul (AOUT) | D34 |
| ⚫ Svart (GND) | GND |
| 🔴 Röd (VCC) | VIN |

[ bild på kopplingen ]

### 2. Förbered Arduino IDE
1. **File → Preferences → Additional boards manager URLs:**
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. **Boards Manager:** installera **esp32**.
3. **Library Manager:** installera **PubSubClient**.
4. **Tools → Board:** välj **ESP32 Dev Module** och rätt port.

### 3. Ladda upp koden
1. Öppna [`esp32/vaxtkollen/vaxtkollen.ino`](esp32/vaxtkollen/vaxtkollen.ino).
2. Fyll i ditt wifi:
   ```cpp
   const char* wifiNamn = "DITT_WIFI_NAMN";
   const char* wifiLosen = "DITT_LOSENORD";
   ```
3. Klicka på **Upload** (pilen, inte bocken).
4. Öppna **Serial Monitor** och välj **115200 baud**.

✅ Du ser `Skickade: 45 %` var 5:e sekund.

### 4. Kalibrera sensorn
Sensorn ger **högt värde när det är torrt** och **lågt när det är blött**. Mät själv och skriv in dina värden:

```cpp
int torr = 2900;   // sensorn i luften
int blot = 1040;   // sensorn i nyvattnad jord
```

`map(varde, torr, blot, 0, 100)` gör om värdet till procent.

### 5. Kontrollera att data skickas
Skriv i terminalen:
```
mosquitto_sub -h test.mosquitto.org -t "mdu/vaxtkollen/#" -v
```
✅ Du ser `mdu/vaxtkollen/jordfukt 45`.

### 6. Starta Node-RED
1. Installera och starta:
   ```
   npm install -g --unsafe-perm node-red
   node-red
   ```
2. Öppna `http://127.0.0.1:1880`.
3. **≡ → Manage palette → Install:** `@flowfuse/node-red-dashboard`
4. **≡ → Import:** välj [`node-red/vaxtkollen-flode.json`](node-red/vaxtkollen-flode.json).
5. Klicka på **Deploy**.

![Flödet i Node-RED](node-red/bilder/flode.jpg)

### 7. Öppna dashboarden
Gå till `http://127.0.0.1:1880/dashboard`.

✅ Växten, dagar kvar och diagrammet uppdateras.

![Dashboarden](node-red/bilder/dashboard.jpg)

### 8. Sätt sensorn i växten
1. Stick ner sensorn i jorden, upp till den vita linjen.
2. [ skyddet för sensorn ]
3. Vattna med 2 dl.

✅ Fukten går upp mot 100 %.

### Om något går fel

| Problem | Lösning |
|---|---|
| Konstiga tecken i Serial Monitor | Välj 115200 baud |
| Gamla programmet körs | Klicka på **Upload**, inte bara på bocken |
| `npm` finns inte | Installera Node.js först |
| Dashboarden syns bara till hälften | Sätt template-nodens storlek till **auto** |

Hela resan med skisser, tester och misstag finns i [loggboken](log.md).

