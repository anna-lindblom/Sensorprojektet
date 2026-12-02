# Växtkollen
Ett projekt av: 
- Anna Lindblom
- Abraham Araos
- Mirav Said
- Anton Kumlin

## Projektidé och syfte
Vi vill skapa ett digitalt system som hjälper människor att ta hand om sina krukväxter genom att säga till när de behöver vattnas. En sensor mäter jordfuktigheten i krukan och mätvärdet skickas till en app som visar växtens status och räknar ner dagar tills det är dags att vattna igen. Antalet dagar räknas ut genom mätvärdets historik som också går att se i appen. 

Syftet med Växtkollen är att hjälpa användaren komma ihåg när växten ska vattnas och på så sätt underlätta skötseln av den.

## Användare och kontext
Vår användare är en person som har en eller flera krukväxter i hemmet, någon som inte har så stor erfarenhet eller kunskap om växter, som lätt glömmer bort att vattna och har svårt att hålla sina växter vid liv. Personen föredrar att använda mobilen framför datorn då den är mer lättillgänglig och man alltid har den med sig.

## Hur systemet fungerar
Sensorn i krukan mäter jordfuktigheten i procent och skickar datan till appen i mobilen. Mätningen sker en gång per dygn. I appen sammanställs mätvärdena i en graf och efter några dagar finns en historik som talar om hur snabbt jorden har torkat upp. Beroende på vilken krukväxt det är finns en förutbestämd lägstanivå för jordfuktigheten och när värdet sjunker under den är det dags att vattna.

### Avgränsning
I det här projektet har vi valt att avgränsa oss till en krukväxt, en garderobsblomma, för att omfattningen av projektet ska vara genomförbart inom den tidsram vi har att förhålla oss till.

## Sensor
- Jordfuktsensor - sticks ner i jorden och mäter jordfuktigheten i procent.
<img width="400" alt="Jordfuktighetssensorn vi använder oss av i det här projektet" src="https://github.com/user-attachments/assets/207cf1c1-8814-446f-b506-69e5b9421487" />

## Kunskap och nytta
Genom dagliga sensorvärden och historik ser man hur fort växter torkar upp efter en vattning, hur många dagar det tar tills det är dags för nästa vattning. Det blir då lättare för användaren att hålla växten vid liv eftersom hen får en påminnelse om att vattna i tid, innan växten torkar ut och vissnar helt, och inte heller vattnar för tidigt och dränker växten.

## Presentation och visualisering
<img width="400" alt="Förslag på visualisering med nedräkning och växt som ledsnar mer desto torrare den blir" src="dashboard/bilder/dag0.png" />

### Vad som visas 
- Nedräkning - antal dagar kvar till nästa vattning
- Illustration - en växt som gradvis blir mer ledsen desto mer den torkar
- Färgindikatorer:
  - Grön = bra nivå
  - Gul = börjar bli för torrt
  - Röd = vattna nu

## Vår tidsplan
[Tidsplan](https://github.com/anna-lindblom/Sensorprojektet/blob/main/Tidsplan.md)

## Projektets loggbok
[Loggbok Växtkollen](https://github.com/anna-lindblom/Sensorprojektet/blob/main/log.md)

