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
- Vattnet följer rören ruta för ruta. Om det når ett rör som inte passar, en tom ruta eller kanten av planen läcker det, och spelet är slut.
- Varje rör som vattnet passerar ger poäng. Når du **200 poäng** har du klarat nivån.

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

### Efter en klarad nivå

| Knapp | Funktion |
|---|---|
| **SET** | Gå vidare till nästa nivå |
| **RST** | Tillbaka till huvudmenyn |

---

## Hårdvara

- **DTEK-V** (DE10-Lite med RISC-V-processorn som används i kursen)
- **VGA-skärm** (320×240, 8-bitars färg i formatet `RRRGGGBB`)
- **5-vägs navigeringsjoystick** med mittknapp samt knapparna SET och RST, kopplad till GPIO-kontakten

> **Tips:** Joystickmodulen har inga egna pull-up-motstånd. Utan dem "flyter" ingångarna, och markören kan börja röra sig av sig själv. Koppla därför COM till GND och ett motstånd på cirka 10 kΩ från varje signal till **3,3 V**. Använd aldrig 5 V.

---

## Teknisk översikt

- **Ingen standardbiblioteksmiljö.** Spelet körs bare metal, så funktioner som `printf`, `rand` och `malloc` finns inte. Utskrifter, slumptal och talkonvertering är egenskrivna.
- **Timeravbrott styr takten.** Avbrottet sätter bara flaggor. Huvudloopen läser joysticken, flyttar vattnet och ritar, så avbrottshanteraren hålls kort och spellogiken körs aldrig samtidigt från två håll.
- **Slumptal** kommer från en xorshift-generator som blandas med timerns räknarvärde. Människors reaktionstid gör därför varje omgång olik den förra.
- **Joysticken avstudsas i mjukvaran.** En riktning räknas först när signalen har varit stabil under några avläsningar.
- **Grafiken är sprites.** De ligger som `const`-arrayer i `RRRGGGBB`-format, där `0xE3` betyder genomskinlig pixel. Varje tema samlas i en `Theme`-struct (`themes[0]`–`themes[4]`), så att byta tema är att byta pekare.

---

## Gjort av

**Arvid Björne** och **Theodor Poli**: IS1500 Datorteknik och komponenter, KTH, hösten 2026.