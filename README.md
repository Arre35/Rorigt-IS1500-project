# Rörigt

**Rörigt** är ett pusselspel i C för DTEK-V-kortet (DE10-Lite), skrivet som projekt i kursen **IS1500 Datorteknik och komponenter** vid KTH. Spelet bygger på klassikern *Pipe Mania*: vatten börjar snart flöda ur en startbehållare, och du har ont om tid att lägga ut rör som leder det vidare. Läcker vattnet ut är det game over.

Allt ritas direkt till en VGA-skärm i 320×240 pixlar med 8-bitars färg.

---

## Setup

1. Se till att ha DTEK-V toolchain nedladdad och konfigurerad.
2. Navigera till projektets hem-mapp som innehåller Makefile.
3. Kompilera projektet med 'make'-kommandot.
4. Koppla in DTEK-V brädans USB-blaster till datorn, VGA-porten till en bildskärm och joysticken enligt kopplingsinstruktionen nedan. (Använd Player 1)
5. Starta spelet med 'dtekv-run main.bin'.

![Kopplingsinstruktion för 5D-joystick](joystick_connect.png)
---



## Spelidé

- Spelplanen är ett rutnät. På en av rutorna står **startröret**, och därifrån kommer vattnet att flöda.
- Till vänster syns **pipelinen**, en kö med de rör du får lägga härnäst. Du väljer själv var varje rör hamnar.
- Innan vattnet börjar rinna finns en **grace period**. Mätaren till höger visar hur lång tid du har kvar.
- Du kan **byta ut ett rör** som redan ligger på planen, så länge det inte har vatten i sig. Bytet tar en kort stund.
- Vattnet följer rören ruta för ruta. Om det når ett rör som inte passar, en tom ruta eller kanten av planen läcker det, och omgången är slut.
- När vattnet har läckt ut räknas poängen ihop. Överstiger de **200 poäng** är nivån klarad (*Level Complete*), annars blir det *Game Over*.

### Poäng

| Händelse | Poäng |
|---|---|
| Vattnet når ett nytt rör | **+10** |
| Du byter ut ett rör | **−5** |
| Ett rör ligger kvar oanvänt när omgången är slut | **−5** per rör |

Poängen visas på skärmen under spelets gång, och även på kortets 7-segmentsdisplay.

---

## Nivåer

Spelet har fem nivåer, och de blir svårare för varje steg:

| Svårare med varje nivå | Vad det betyder |
|---|---|
| ⏱️ Kortare grace period | Mindre tid att planera innan vattnet börjar flöda |
| 💧 Snabbare vätskeflöde | Vattnet rör sig snabbare genom rören |
| 🧱 Fler trasiga rutor | Fler rutor där det inte går att lägga rör |

Varje nivå har dessutom sitt eget tema.

---

## De fem temana

| Nivå | Tema | Utseende |
|---|---|---|
| 1 | **Original** | Skiffergrå plåtväggar, röda rör och klart blått vatten |
| 2 | **Blueprint** | En marinblå ritning med cyanfärgat rutnät, som om banan fortfarande vore på ritbordet |
| 3 | **Rost & Mossa** | Gamla, mossiga rör med rostfläckar och grumligt vatten |
| 4 | **Radioaktiv** | Gul- och svartrandade varningsrör, självlysande grön vätska och strålningsskyltar |
| 5 | **Mässing** | Blankpolerade mässingsrör i guld och glödande orange vätska |

Varje tema har en egen huvudmeny, en egen bakgrund och egna färger på rör, startbehållare, ramar, explosioner och poängmätare. Själva spelrutorna är grå i alla teman.

---

## Kontroller

### I menyn – välj nivå med switcharna

Ställ in nivåns nummer **binärt** med switcharna på kortet medan du är i huvudmenyn:

| Nivå | Switchar (binärt) |
|---|---|
| 1 | `001` |
| 2 | `010` |
| 3 | `011` |
| 4 | `100` |
| 5 | `101` |

Tryck sedan in joysticken för att starta.

### Under spelet – joystick

| Kontroll | Funktion |
|---|---|
| Joystick upp / ner / vänster / höger | Flytta markören på rutnätet |
| Tryck in joysticken (mittknappen) | Lägg nästa rör från pipelinen på markerad ruta |

### När omgången är slut

| Knapp | Funktion |
|---|---|
| **SET** | Gå vidare till nästa nivå (efter *Level Complete*) |
| **RST** | Tillbaka till huvudmenyn |

---

## Hårdvara

- **DTEK-V** (DE10-Lite med RISC-V-processorn som används i kursen)
- **VGA-skärm** (320×240, 8-bitars färg i formatet `RRRGGGBB`)
- **5-vägs navigeringsjoystick** med mittknapp samt knapparna SET och RST, kopplad till GPIO-kontakten
- **Switchar** för att välja nivå och **7-segmentsdisplayen** som visar poängen

> **Känt problem:** Joystickmodulen har inga egna pull-up-motstånd, så ingångarna kan plocka upp störningar från händerna, och markören kan då röra sig av sig själv. Vi har gått runt problemet genom att hålla kortet så att händerna inte rör vid kablarna. Den riktiga lösningen är ett motstånd på cirka 10 kΩ från varje signal till **3,3 V** (aldrig 5 V), med COM kopplad till GND.

---

## Teknisk översikt

- **Ingen standardbiblioteksmiljö.** Spelet körs bare metal, så funktioner som `printf`, `rand` och `malloc` finns inte. Utskrifter, slumptal och talkonvertering är egenskrivna.
- **Speltick med timeravbrott.** Kortets inbyggda timer och avbrott driver spelets tick.
- **Joysticken pollas** från tickfunktionen, med en fördröjning så att en snabb rörelse inte flyttar markören för långt.
- **Slumpmässiga rör.** Timern ger ett slumpfrö, och en egen kö anpassad till vår `Pipe`-typ fylls med slumpmässiga rör.
- **Rör som bitar.** Varje rörtyp är ett 4-bitars tal där varje bit står för en öppning: den minst signifikanta biten är uppåt och resten följer medurs. Ett vågrätt rör är alltså `1010` (höger + vänster). Med AND mellan rör och riktning avgörs om vattnet kan flöda in, och med XOR vilken öppning det lämnar röret genom.
- **Grafiken är sprites.** De ligger som `const`-arrayer i `RRRGGGBB`-format, där `0xE3` betyder genomskinlig pixel. Varje tema samlas i en `Theme`-struct (`themes[0]`–`themes[4]`), så att byta tema är att byta pekare.

---

## Gjort av

**Arvid Björne** (VGA-grafik och sprite-rendering) och **Theodor Poli** (spellogik), även om det mesta utvecklades tillsammans. IS1500 Datorteknik och komponenter, KTH, hösten 2026.

Bakgrunder, menyer och sprites togs fram med hjälp av AI.