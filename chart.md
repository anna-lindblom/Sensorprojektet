# Växtkollen lärdomar

## Det här behövs för Chart.js
Chart.js är ett verktyg som ritar diagram åt oss. Vi behöver inte rita linjer och punkter själva. För att det ska fungera behövs tre saker.
#
### 1. Hämta Chart.js
```html
<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
```
Den här raden hämtar Chart.js från nätet. Det kallas __CDN__. Raden läggs i `<head>`, så att Chart.js finns innan diagrammet ska ritas.
#
### 2. En yta att rita på
```html
<canvas id="myChart"></canvas>
```
`<canvas>` är en tom yta på sidan, ungefär som ett tomt papper. Chart.js ritar diagrammet där. `id` är namnet, så att JavaScript hittar rätt canvas.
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
Här säger vi vad Chart.js ska rita.
- `type` är vilket diagram, till exempel `bar` (stapel) eller `line` (linje).
- `labels` är texten under diagrammet.
- `data` är värdena som ska visas.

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
För knappar för att utvidga en graf som visar historiken.
#
Hur vi visualiserade __krukväxten__:

För att visa växten använde vi __SVG__. 
```html
<svg viewBox="0 0 240 240" width="100%">
```
SVG gör det möjligt att __skapa grafik__ direkt i HTML utan att använda bilder.

För __jorden__ och __krukan__ använde vi oss ut av `<polygon>`.
```html
<polygon points="70,130 170,130 162,232 78,232" fill="#2C2C2A"/>
<polygon id="jord" points="77,140 163,140 156,224 84,224" fill="#8B6A42"/>
```

För att visa ändringen av __fuktnivån__, alltså visualiseringen av vattennivån använde vi elementet `<rect>`.
```html
<rect x="66" y="124" width="108" height="10" rx="3" fill="#1F1F1D"/>
<rect id="fukt" x="70" y="180" width="100" height="60" fill="#378ADD" opacity="0.35"/>
```

När värdena ändras kan __Javascript__ ändra dessa objekt för att visa den respektive fuktighetsnivån.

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

Vi använde även CSS för att skapa ett kortliknande innehåll för dashboarden:
```CSS
.kort {
    background: #ffffff;
    border-radius: 12px;
    padding: 1.25rem;
}
```
Detta gör att informationen visas på ett tydligare sätt.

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
Diagrammet är från början dolt men efter en musklick blir den synlig.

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
Här visar vi hur ett mätvärde går från blomman till diagrammet på skärmen. Det sker i fem steg.
```
Sensor → ESP32 → MQTT → Webbsida → Diagram
```
#
### 1. Sensorn mäter
```cpp
int varde = analogRead(34);
```
Sensorn sitter i jorden och mäter hur blöt den är. Den ger ett tal, till exempel 1200. Torr jord ger ett högt tal och blöt jord ger ett lågt tal.
#
### 2. ESP32 gör om till procent
```cpp
int procent = map(varde, 2900, 1040, 0, 100);
```
Ett tal som 1200 säger inget för användaren. Därför gör ESP32 om det till procent med `map()`. Vi mätte själva att 2900 är torrt (0 %) och 1040 är blött (100 %).
#
### 3. ESP32 skickar
```cpp
mqtt.publish("mdu/vaxtkollen/jordfukt", String(procent).c_str());
```
ESP32 skickar procenten över wifi med __MQTT__. Den skickar till en adress som heter __topic__. Vår topic är `mdu/vaxtkollen/jordfukt`.
#
### 4. Webbsidan tar emot
```js
klient.subscribe('mdu/vaxtkollen/jordfukt');
```
Webbsidan lyssnar på samma topic. Varje gång ESP32 skickar ett värde, får webbsidan det direkt.
#
### 5. Diagrammet får en ny punkt
```js
ch.data.datasets[0].data.push(v);
ch.update();
```
Datan i diagrammet är en lista. `push` lägger till det nya värdet sist i listan. `update` ritar om diagrammet, så att den nya punkten syns.

## Vårt diagram
![Diagrammet i vår dashboard](node-red/bilder/dashboard-historik.jpg)

Det här är diagrammet i vår dashboard. Det visas när man trycker på __Visa historik__.

Vi valde ett __linjediagram__, eftersom fukten ändras över tid. En linje visar tydligt om något går upp eller ner.

- __Den blå linjen__ är fukten. Den går ner när jorden torkar.
- __Den röda streckade linjen__ är gränsen, 30 %. Under den ska man vattna.
- Med diagrammet lär sig användaren __hur länge vattnet räcker__, till exempel en vecka.
#
## Det vi ändrade efter feedback
Vi fick feedback från Johan och ändrade två saker.

| Feedback | Det vi gjorde |
|---|---|
| För mycket på skärmen | Diagrammet är dolt bakom __Visa historik__ |
| Statusen såg ut som en knapp | Nu är det bara text med en färgad prick |

Nu ser användaren det viktigaste först: __hur många dagar det är kvar__ till vattning.
