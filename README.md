# Växtkollen

**En sensor i växtens jord talar om när och hur mycket du ska vattna.**

![Dashboarden](dashboard/bilder/hist.png)

## Agenda
- [Analys av användare och kontext](#analys-av-användare-och-kontext)
- [Bygg Växtkollen steg för steg](#bygg-växtkollen-steg-för-steg)
- [Demonstration](#demonstration)

---

## Analys av användare och kontext

### 1. Användaren
- Har krukväxter hemma men **kan inte så mycket om växter**
- Vet att växten behöver vatten men **glömmer att vattna**
- Vet inte **hur mycket** eller **hur ofta**
- Använder hellre **mobilen**, eftersom den är mer lättillgänglig

### 2. Kontexten
- Växten står **i fönstret hemma**
- Användaren går förbi den **varje dag**
- Det **syns inte** när jorden börjar bli torr
- Det märks först när växten redan har vissnat

### 3. Designanpassning

| Användarens behov | Så anpassar vi designen |
|---|---|
| Vet inte hur mycket vatten | Exakt mängd, **"Ge 2 dl vatten"** |
| Vet inte hur ofta och glömmer | En stor siffra visar **dagar kvar** till vattning |
| Kan inte så mycket om växter | **Enkelt språk** och en växt som ser **glad eller ledsen** ut |
| Tittar snabbt | Färgerna **grönt, gult och rött** visar läget |

✅ Den viktigaste anpassningen tar bort **osäkerheten** och minskar den **kognitiva belastningen** (cognitive load).

### 4. Förväntad kunskap

| DIKW | I Växtkollen |
|---|---|
| Data | Sensorn ger värdet **1200** |
| Information | **"93 %, 7 dagar kvar"** |
| Kunskap | **Hur ofta just min växt** behöver vatten |

- **I stunden:** när och hur mycket man ska vattna
- **Över tid:** historiken visar ett mönster
- **Komma ihåg:** dashboarden fortsätter att påminna

![Historiken i dashboarden](node-red/bilder/dashboard-historik.jpg)

### 5. Avgränsningar
- **En växt**, en garderobsblomma
- **2 dl vatten** varje gång
- Jorden antas torka **cirka 9 % per dag**

---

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

<img src="dashboard/bilder/koppling.jpeg" width="300">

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

I vårt experiment har vi varje 10 minuter för att få ett rimligt resultat.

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

### Koden vi har använt

[Dashboard-kod](node-red/vaxtkollen-flode.json)

[Vår websida kod](dashboard/live.html)

[Kod för mikroprocessor - Arduino](esp32/vaxtkollen/vaxtkollen.ino)

### Om något går fel

| Problem | Lösning |
|---|---|
| Konstiga tecken i Serial Monitor | Välj 115200 baud |
| Gamla programmet körs | Klicka på **Upload**, inte bara på bocken |
| `npm` finns inte | Installera Node.js först |
| Dashboarden syns bara till hälften | Sätt template-nodens storlek till **auto** |

Hela resan med skisser, tester och misstag finns i [loggboken](log.md).

---

## Demonstration

![Så fungerar Växtkollen](dashboard/bilder/sa-funkar-det.svg)

| Steg | Vad händer | Begrepp |
|---|---|---|
| 1. Känner | Blötare jord ger **lägre** värde: ~1250 → ~1040 | Analog signal |
| 2. Räknar | ESP32 gör om värdet till 0–100 % | `analogRead`, kalibrering, `map()` |
| 3. Skickar | Procenten skickas över wifi | MQTT: publish, broker, topic |
| 4. Visar | Dashboarden på datorn uppdateras direkt | Node-RED: subscribe |

<table>
<tr>
<td align="center"><img src="dashboard/bilder/dag7.png" width="220"><br><b>Torr</b></td>
<td align="center">➜<br>💧 Vi vattnar</td>
<td align="center"><img src="dashboard/bilder/dag0.png" width="220"><br><b>Blöt</b></td>
</tr>
</table>

- **Feedback:** man ser direkt att vattnet hjälper.
- **Låg kognitiv belastning:** färg och växt visar läget utan text.
- **Linjediagram (Lab 3):** visar hur fukten ändras över tid.
