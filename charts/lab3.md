# Charts LAB 3 - Växtkollen

Ett diagram som visar hur vår data **kan** se ut när sensorn har mätt i en vecka.

## Datan

Datan är påhittad men bygger på våra mätningar. Vi vattnade med 2 dl och sensorn visade 100 %. Vi gissar att jorden torkar cirka 9 % per dag.

| Dag | Fukt |
|---|---|
| Tis 8/12 | 100 % |
| Ons 9/12 | 91 % |
| Tor 10/12 | 82 % |
| Fre 11/12 | 73 % |
| Lör 12/12 | 64 % |
| Sön 13/12 | 55 % |
| Mån 14/12 | 46 % |
| Tis 15/12 | 37 % |
| Ons 16/12 | 28 % |

## Diagrammet

Vi valde ett **linjediagram**, eftersom datan ändras över tid. Den röda streckade linjen visar gränsen 30 %. Där ska man vattna.

![Resultat](lab3-resultat.png)

## Koden

Hela filen finns i [lab3.html](lab3.html).

Länk till Chart.js i `<head>`:

```html
<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
```

En canvas där diagrammet ritas:

```html
<canvas id="myChart"></canvas>
```

Datan. Vi har två dataset, ett för fukten och ett för gränsen:

```js
const myLabels = ['Tis 8/12', 'Ons 9/12', 'Tor 10/12', 'Fre 11/12', 'Lör 12/12', 'Sön 13/12', 'Mån 14/12', 'Tis 15/12', 'Ons 16/12'];
const myValues = [100, 91, 82, 73, 64, 55, 46, 37, 28];
const myLimit = [30, 30, 30, 30, 30, 30, 30, 30, 30];
```

Inställningarna för diagrammet:

```js
const myChartConfig = {
  type: 'line',
  data: {
    labels: myLabels,
    datasets: [
      { label: 'Jordfukt (%)', data: myValues, borderColor: '#2a78d6', fill: true },
      { label: 'Dags att vattna (30 %)', data: myLimit, borderColor: '#d03b3b', borderDash: [6, 4], pointRadius: 0 }
    ]
  },
  options: {
    scales: { y: { min: 0, max: 100 } }
  }
};

new Chart(ctx, myChartConfig);
```

## Vad diagrammet visar

- Fukten sjunker lika mycket varje dag.
- Onsdag 16/12 går linjen under 30 %. Då ska man vattna igen.
- 2 dl vatten räcker alltså i ungefär **7 dagar**.

## Kommentarer

- `borderDash: [6, 4]` gör linjen streckad.
- `pointRadius: 0` tar bort prickarna på gränslinjen.
- `min: 0, max: 100` gör att y-axeln alltid går från 0 till 100 %.
- När sensorn har mätt i en vecka byter vi `myValues` mot riktiga värden.
