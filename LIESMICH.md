# bumprev

`bumprev` ist ein kleines Werkzeug zur Verwaltung von Revisionsnummern,
das vom Amiga-Entwicklungswerkzeug inspiriert wurde. Es verwahrt den
Revisionszaehler getrennt vom Quellcode und erzeugt passende Include-Dateien
fuer C und Assembler fuer ein Programm oder eine Bibliothek.

## Funktionsweise

Zum Ausfuehren von `bumprev` werden eine Hauptversion und ein Anwendungsname
benoetigt:

```sh
bumprev <version> <name>
```

Zum Beispiel:

```sh
bumprev 37 myapp
```

Wenn `<name>` nicht bereits auf `_rev` endet, normalisiert bumprev ihn zu
`<name>_rev` und erstellt oder aktualisiert:

- `<name>_rev.rev` - die aktuelle Revisionsnummer;
- `<name>_rev.h` - C-`#define`-Werte;
- `<name>_rev.i` - Assembler-Makros und numerische Werte.

Beim ersten Lauf beginnt die Revision bei `1`. Jeder weitere Lauf erhoeht sie.
Die Hauptversion wird bei jedem Aufruf angegeben, und das Datum wird auf das
lokale Datum des Systems im Format `TT.MM.JJJJ` gesetzt.

## Erzeugter C-Header

Bei `bumprev 37 myapp` enthält die C-Include-Datei in etwa folgende Werte:

```c
#define VERSION     37
#define REVISION    1
#define DATE        "27.12.2026"
#define VERS        "myapp 37.1"
#define VSTRING     "myapp 37.1 (27.12.2026)\r\n"
#define VERSTAG     "\0$VER: myapp 37.1 (27.12.2026)"
```

- `VERSION` und `REVISION` sind numerische Werte fuer die Hauptversion und die Revision.
- `DATE` enthält das Erstellungsdatum.
- `VERS` enthält den lesbaren Namen und die Version.
- `VSTRING` ergänzt das Datum sowie CR/LF-Zeichen.
- `VERSTAG` enthält das Standard-Amiga-`$VER:`-Versionskennzeichen.

## Erzeugtes Assembler-Include

Das aus denselben Eingaben erzeugte Assembler-Include stellt bereit:

```asm
VERSION     EQU 37
REVISION    EQU 1

DATE        MACRO
            dc.b '27.12.2026'
            ENDM

VERS        MACRO
            dc.b 'myapp 37.1'
            ENDM

VSTRING     MACRO
            dc.b 'myapp 37.1 (27.12.2026)',13,10,0
            ENDM

VERSTAG     MACRO
            dc.b 0,'$VER: myapp 37.1 (27.12.2026)',0
            ENDM
```

Fügen Sie `myapp_rev.i` in Assembler-Module ein und verwenden Sie `VERSION`,
`REVISION`, `VSTRING` oder `VERSTAG`, statt Versionsinformationen mehrfach
fest einzutragen.

## Einbindung

Erzeugen Sie die Dateien vor dem Kompilieren oder Assemblieren des Projekts und
binden Sie die passende erzeugte Datei in Module ein, die Versionsinformationen
bereitstellen:

```make
bumprev 37 myapp
```

In C:

```c
#include "myapp_rev.h"

UBYTE version_tag[] = VERSTAG;
```

In Assembler:

```asm
include "myapp_rev.i"

IDString:
            VSTRING
```

Wenn die Revisionsgenauigkeit wichtig ist, vermeiden Sie den Aufruf von bumprev
bei jedem normalen Build. Die ursprüngliche Amiga-Dokumentation weist darauf
hin, dass dies zu häufige Revisionsschritte verursachen kann.

## Erstellen

Mit CMake:

```sh
cmake -S . -B build
cmake --build build
```

Die ausführbare Datei befindet sich unter `build/bumprev`.

Eine Autotools-Build-Konfiguration ist ebenfalls enthalten:

```sh
./configure
make
make check
```

## Tests

Die Kompatibilitätstests werden über CTest ausgeführt:

```sh
cmake --build build
ctest --test-dir build --output-on-failure
```

Die Tests decken das erste Ausführen, wiederholte Erhöhungen, Namen mit und
ohne `_rev`, bestehende und negative Revisionen, Leerzeichen und führende Nullen,
große Dezimalwerte, ungültige Revisionen und fehlende Argumente ab.

## Hinweise

- Löschen Sie `<name>_rev.rev`, um die Revisionsnummerierung wieder bei `1`
  zu starten; dies ist bei einem Wechsel der Hauptversion erforderlich.
- Behalten Sie Hauptversionswechsel ausdrücklich bei. Die Revisionsdatei ist
  vom Versionsargument unabhängig.
- Die Implementierung akzeptiert Dezimalrevisionen beliebiger Größe und
  normalisiert führende Nullen und negativ geschriebene Nullen vor der Erhöhung.
- Der übergebene Name wird als Basisname behandelt: `_rev` wird angehängt,
  wenn es fehlt, und beim Erzeugen von `VERS`, `VSTRING` und `VERSTAG` nur
  aus dem `_rev`-Suffix entfernt.
