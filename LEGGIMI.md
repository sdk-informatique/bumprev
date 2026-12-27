# bumprev

`bumprev` è una piccola utility per la numerazione delle revisioni ispirata allo
strumento per sviluppatori Amiga. Mantiene il contatore delle revisioni fuori
dal codice sorgente e genera file di inclusione corrispondenti per C e assembly
per un programma o una libreria.

## Come funziona

L'esecuzione di `bumprev` richiede una versione principale e un nome applicazione:

```sh
bumprev <versione> <nome>
```

Per esempio:

```sh
bumprev 37 myapp
```

Se `<nome>` non termina già con `_rev`, bumprev lo normalizza in
`<nome>_rev` e crea o aggiorna:

- `<nome>_rev.rev` - il numero di revisione corrente;
- `<nome>_rev.h` - valori C con `#define`;
- `<nome>_rev.i` - macro e valori numerici assembly.

La prima esecuzione imposta la revisione a `1`. Ogni esecuzione successiva la
incrementa. La versione principale viene fornita a ogni invocazione e la data
viene impostata sulla data locale del sistema nel formato `GG.MM.AAAA`.

## Header C generato

Per `bumprev 37 myapp`, il file di inclusione C contiene valori equivalenti a:

```c
#define VERSION     37
#define REVISION    1
#define DATE        "27.12.2026"
#define VERS        "myapp 37.1"
#define VSTRING     "myapp 37.1 (27.12.2026)\r\n"
#define VERSTAG     "\0$VER: myapp 37.1 (27.12.2026)"
```

- `VERSION` e `REVISION` sono valori numerici della versione principale e della revisione.
- `DATE` contiene la data di compilazione.
- `VERS` contiene il nome leggibile e la versione.
- `VSTRING` aggiunge la data e i caratteri CR/LF.
- `VERSTAG` contiene il tag di versione Amiga standard `$VER:`.

## Include assembly generato

L'include assembly generato dagli stessi dati fornisce:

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

Includere `myapp_rev.i` nei moduli assembly e utilizzare `VERSION`, `REVISION`,
`VSTRING` o `VERSTAG` invece di duplicare le informazioni sulla versione.

## Integrazione

Generare i file prima della compilazione o dell'assemblaggio del progetto e
includere il file generato appropriato nei moduli che espongono le informazioni
di versione:

```make
bumprev 37 myapp
```

In C:

```c
#include "myapp_rev.h"

UBYTE version_tag[] = VERSTAG;
```

In assembly:

```asm
include "myapp_rev.i"

IDString:
            VSTRING
```

Evitate di chiamare bumprev ad ogni normale compilazione se la precisione della
revisione è importante; la documentazione Amiga originale avverte che questo
può incrementare le revisioni più spesso del necessario.

## Compilazione

Con CMake:

```sh
cmake -S . -B build
cmake --build build
```

L'eseguibile si trova in `build/bumprev`.

È inclusa anche una configurazione di compilazione Autotools:

```sh
./configure
make
make check
```

## Test

Eseguire i test di compatibilità tramite CTest:

```sh
cmake --build build
ctest --test-dir build --output-on-failure
```

I test coprono la prima esecuzione, gli incrementi ripetuti, i nomi con e senza
`_rev`, le revisioni esistenti e negative, gli spazi e gli zeri iniziali, i
valori decimali grandi, le revisioni non valide e gli argomenti mancanti.

## Avvertenze

- Eliminare `<nome>_rev.rev` per riavviare la numerazione della revisione a `1`;
  è necessario in caso di cambio della versione principale.
- Gestire esplicitamente i cambiamenti della versione principale. Il file della
  revisione è indipendente dall'argomento di versione.
- L'implementazione accetta revisioni decimali di dimensioni arbitrarie e
  normalizza gli zeri iniziali e i valori zero con segno negativo prima
  dell'incremento.
- Il nome fornito è trattato come nome base: `_rev` viene aggiunto se assente
  e rimosso solo dal suffisso `_rev` durante la generazione di `VERS`,
  `VSTRING` e `VERSTAG`.
