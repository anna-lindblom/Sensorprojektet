# Växtkollen lärdomar

## Det här behövs för Chart.js
Tre saker behövs.
#
### 1. Hämta Chart.js
```html
<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
```
Hämtar Chart.js från nätet.
#
### 2. En yta att rita på
```html
<canvas id="myChart"></canvas>
```
Ett tomt papper för diagrammet.
#
### 3. Säg vad som ska ritas
```js
new Chart(document.getElementById('myChart'), {
  type: 'bar',
  data: {
    labels: ['Mån', 'Tis'],
    datasets: [{ data: [90, 80] }]
  }
});
```
`type` = vilket diagram. `labels` = texten under. `data` = värdena.

## HTML/CSS-kod
Länkar till full kod:
[HTML](dashboard/index.html) · [CSS](dashboard/css/style.css)

### HTML - Sidans struktur
HTML används för att skapa innehållet på en webbsida. I vårt projekt användes HTML för att bygga upp dashboarden som visar information om växtens jordfuktighet på ett lättläsligt sätt.
#
Klassiska exempel:
```html
<div class="ram">
    <div class="kort">
```
`<div>`används för att gruppera innehåll och skapa tydlig struktur på sidan.

Vi använde även HTML-element som:
```html
<button id="visa">Visa historik ▼</button>
```
För knappar för att utvidga en graf som visar historiken,

och `<canvas>`för att sätta upp diagrammets område:
```html
<canvas id="hist"></canvas>
```
#
Hur vi visualiserade __krukväxten__:

För att visa växten använde vi __SVG__. 
```html
<svg viewBox="0 0 240 240" width="100%">
```
SVG gör det möjligt att __skapa grafik__ direkt i HTML utan att använda bilder.

För __jorden__ använde vi oss ut av `<polygon>`.
```html
<polygon points="70,130 170,130 162,232 78,232" fill="#2C2C2A"/>
<polygon id="jord" points="77,140 163,140 156,224 84,224" fill="#8B6A42"/>
```

För att visa __fuktnivån__, alltså hur ledsen eller glad växten ser ut, använde vi `<rect>`.
```html
<rect x="66" y="124" width="108" height="10" rx="3" fill="#1F1F1D"/>
<rect id="fukt" x="70" y="180" width="100" height="60" fill="#378ADD" opacity="0.35"/>
```

När värdena ändras kan __Javascript__ ändra dessa objekt för att visa hur torr eller blöt växten är.

![växtkrukan](dashboard/bilder/kruk.gif)

#
### CSS - Sidans utseende
CSS används för att bestämma hur HTML-element ska visas.

Exempel:
```CSS
body {
    background: #f1efe8;
    font-family: system-ui;
}
```
Här ändras bakgrundens färg och typsnitt.

Vi använde även CSS för att skapa en kortliknande behållare för dashboarden:
```CSS
.kort {
    background: #ffffff;
    border-radius: 12px;
    padding: 1.25rem;
}
```
Detta gör att informationen visas på ett tydligare sätt.

<img src="dashboard/bilder/kort.png" width="600">
#
CSS används också för att skapa en mjuk animation när användaren visar eller döljer historikdiagrammet.

```CSS
#glid {
 max-height: 0;
 overflow: hidden;
 opacity: 0;
 transition: max-height 0.6s ease, opacity 0.6s ease;
}
```
Diagrammet är från början dolt men sedan blir den synlig

När användaren klickar på knappen så syns diagrammet.

```CSS
#glid.oppen {
 max-height: 600px;
 opacity: 1;
}
```
Diagrammet visas gradvis istället för att dyka upp direkt.

<img src="dashboard/bilder/hist.png" width="550" height="490">

## Från sensor till diagram
```
Sensor → ESP32 → MQTT → Webbsida → Diagram
```
#
### 1. Sensorn mäter
```cpp
int varde = analogRead(34);
```
Ger ett tal, till exempel 1200.
#
### 2. ESP32 gör om till procent
```cpp
int procent = map(varde, 2900, 1040, 0, 100);
```
2900 = torrt. 1040 = blött.
#
### 3. ESP32 skickar
```cpp
mqtt.publish("mdu/vaxtkollen/jordfukt", String(procent).c_str());
```
Skickar procenten över wifi.
#
### 4. Webbsidan tar emot
```js
klient.subscribe('mdu/vaxtkollen/jordfukt');
```
Lyssnar på samma adress.
#
### 5. Diagrammet får en ny punkt
```js
ch.data.datasets[0].data.push(v);
ch.update();
```
`push` lägger till. `update` ritar om.

## Vårt diagram
![Diagrammet i vår dashboard](node-red/bilder/dashboard-historik.jpg)

Vi valde ett __linjediagram__, eftersom fukten ändras över tid.

- Linjen går ner när jorden torkar.
- Röd linje = gränsen. Under den ska man vattna.
- Användaren lär sig hur länge vattnet räcker.
#
## Det vi ändrade efter feedback
| Feedback | Det vi gjorde |
|---|---|
| För mycket på skärmen | Diagrammet är dolt bakom __Visa historik__ |
| Statusen såg ut som en knapp | Nu är det bara text med en färgad prick |
