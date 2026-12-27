# bumprev

`bumprev` est un petit utilitaire de numérotation de révisions inspiré de l'outil
Amiga.
Il conserve le compteur de révision hors du code source et génère des fichiers
d'inclusion compatibles pour le C et l'assembleur.

## Principe

L'utilisation de `bumprev` nécessite un numéro de version majeur et un nom
d'application :

```sh
bumprev <version> <nom>
```

Par exemple :

```sh
bumprev 37 monapp
```

Si `<nom>` ne se termine pas déjà par `_rev`, bumprev le normalise en
`<nom>_rev` puis crée ou met à jour :

- `<nom>_rev.rev` - le numéro de révision courant ;
- `<nom>_rev.h` - les valeurs C exposées par des `#define` ;
- `<nom>_rev.i` - les valeurs et macros utilisables en assembleur.

Le premier lancement initialise la révision à `1`. Chaque lancement suivant
l'incrémente. La version majeure est fournie à chaque invocation et la date est
la date locale du système au format `JJ.MM.AAAA`.

## Fichier d'inclusion C

Pour `bumprev 37 monapp`, le fichier C contient des valeurs équivalentes à :

```c
#define VERSION     37
#define REVISION    1
#define DATE        "27.12.2026"
#define VERS        "monapp 37.1"
#define VSTRING     "monapp 37.1 (27.12.2026)\r\n"
#define VERSTAG     "\0$VER: monapp 37.1 (27.12.2026)"
```

- `VERSION` et `REVISION` représentent les numéros majeur et de révision.
- `DATE` contient la date de génération.
- `VERS` contient le nom lisible et la version complète.
- `VSTRING` ajoute la date ainsi qu'un retour chariot et une fin de ligne.
- `VERSTAG` contient la chaîne Amiga standard `$VER:`.

## Fichier d'inclusion assembleur

Le fichier assembleur généré à partir des mêmes données fournit :

```asm
VERSION     EQU 37
REVISION    EQU 1

DATE        MACRO
            dc.b '27.12.2026'
            ENDM

VERS        MACRO
            dc.b 'monapp 37.1'
            ENDM

VSTRING     MACRO
            dc.b 'monapp 37.1 (27.12.2026)',13,10,0
            ENDM

VERSTAG     MACRO
            dc.b 0,'$VER: monapp 37.1 (27.12.2026)',0
            ENDM
```

Inclure `monapp_rev.i` dans les modules assembleur puis utiliser `VERSION`,
`REVISION`, `VSTRING` ou `VERSTAG` plutôt que dupliquer les informations de
version.

## Intégration

Générer les fichiers avant la compilation ou l'assemblage, puis inclure le
fichier adapté dans les modules qui exposent les informations de version :

```make
bumprev 37 monapp
```

En C :

```c
#include "monapp_rev.h"

UBYTE version_tag[] = VERSTAG;
```

En assembleur :

```asm
include "monapp_rev.i"

IDString:
            VSTRING
```

Éviter d'appeler bumprev à chaque compilation de routine si la fidélité des
révisions est importante ; la documentation Amiga d'origine avertit qu'une
incrémentation à chaque `make` peut produire des révisions plus souvent que
nécessaire.

## Compilation

Avec CMake :

```sh
cmake -S . -B build
cmake --build build
```

L'exécutable se trouve dans `build/bumprev`.

Une configuration de compilation Autotools est également incluse :

```sh
./configure
make
make check
```

## Tests

Exécuter les tests de compatibilité avec CTest :

```sh
cmake --build build
ctest --test-dir build --output-on-failure
```

Les tests couvrent le premier lancement, les incrémentations successives, les
noms avec ou sans suffixe `_rev`, les révisions existantes ou négatives, les
espaces et zéros initiaux, les grandes valeurs décimales, les révisions invalides
et les arguments manquants.

## Points d'attention

- Supprimer `<nom>_rev.rev` pour réinitialiser la numérotation à `1` lors d'un
  changement de version majeure.
- Garder les changements de version majeure explicites : le fichier de révision
  est indépendant de l'argument de version.
- L'implémentation accepte des révisions décimales de taille arbitraire et
  normalise les zéros initiaux ainsi que les valeurs négatives égales à zéro
  avant l'incrémentation.
- Le nom fourni est traité comme un nom de base : `_rev` est ajouté lorsqu'il
  est absent, puis retiré du suffixe `_rev` lors de la construction de `VERS`,
  `VSTRING` et `VERSTAG`.
