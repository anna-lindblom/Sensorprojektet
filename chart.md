# Växtkollen lärdomar

## HTML/CSS-kod
Länkar till full kod:
[HTML](dashboard/index.html) · [CSS](dashboard/css/style.css)

### HTML - Sidans struktur
HTML används för att skapa innehållet på en webbsida. I vårt projekt användes HTML för att bygga upp dashboarden som visar information om växtens jordfuktighet på ett lättläsligt sätt.

Exempel:
```html
<div class="ram">
    <div class="kort">
```
`<div>`används för att gruppera innehåll och skapa tydlig struktur på sidan.

Vi använde även HTML-element som:
```html
<button id="visa">Visa historik ▼</button>
```
För knappar,

och `<canvas>`för att sätta upp diagrammets område:
```html
<canvas id="hist"></canvas>
```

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

Vi använda även CSS för att skapa kort-layouten:
```CSS
.kort {
    background: #ffffff;
    border-radius: 12px;
    padding: 1.25rem;
}
```
Detta gör att informationen visas i ett tydligt kort.

<img src="dashboard/bilder/grid.png" width="1000">