# Växtkollen lärdomar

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
