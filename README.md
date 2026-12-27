# bumprev

`bumprev` is a small revision-numbering utility inspired by the Amiga
developer tool.
It keeps the revision counter outside the source code and generates matching
C and assembly include files for a program or library.

## How it works

Running `bumprev` requires a major version and an application name:

```sh
bumprev <version> <name>
```

For example:

```sh
bumprev 37 myapp
```

If `<name>` does not already end in `_rev`, bumprev normalizes it to
`<name>_rev` and creates or updates:

- `<name>_rev.rev` - the current revision number;
- `<name>_rev.h` - C `#define` values;
- `<name>_rev.i` - assembly macros and numeric values.

The first run starts the revision at `1`. Each later run increments it. The
major version is supplied on every invocation and the date is set to the
system's local date in `DD.MM.YYYY` format.

## Generated C header

For `bumprev 37 myapp`, the C include file contains values equivalent to:

```c
#define VERSION     37
#define REVISION    1
#define DATE        "27.12.2026"
#define VERS        "myapp 37.1"
#define VSTRING     "myapp 37.1 (27.12.2026)\r\n"
#define VERSTAG     "\0$VER: myapp 37.1 (27.12.2026)"
```

- `VERSION` and `REVISION` are numeric major and minor revision values.
- `DATE` contains the build date.
- `VERS` contains the human-readable name and version.
- `VSTRING` adds the date and a CR/LF terminator.
- `VERSTAG` contains the standard Amiga `$VER:` version tag.

## Generated assembly include

The assembly include generated from the same inputs provides:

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

Include `myapp_rev.i` in assembly modules and use `VERSION`, `REVISION`,
`VSTRING`, or `VERSTAG` instead of duplicating version information.

## Integration

Generate the files before compiling or assembling the project, and include the
appropriate generated file in modules that expose version information:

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

Avoid calling bumprev on every routine build if revision fidelity matters;
the original Amiga documentation warns that doing so can bump revisions more
often than necessary.

## Build

With CMake:

```sh
cmake -S . -B build
cmake --build build
```

The executable is available at `build/bumprev`.

An Autotools build configuration is also included:

```sh
./configure
make
make check
```

## Test

Run the compatibility tests through CTest:

```sh
cmake --build build
ctest --test-dir build --output-on-failure
```

The tests cover first-run behavior, repeated bumps, names with and without
`_rev`, existing and negative revisions, whitespace and leading zeroes, large
decimal values, invalid revisions, and missing arguments.

## Caveats

- Delete `<name>_rev.rev` to restart revision numbering at `1`; this is needed
  for a major-version switch.
- Keep major version changes explicit. The revision file is independent of
  the version argument.
- The implementation accepts decimal revisions of arbitrary size and normalizes
  leading zeroes and negative-zero values before incrementing.
- The supplied name is treated as a base name: `_rev` is appended when absent
  and removed only from `_rev` suffixes when producing `VERS`, `VSTRING`, and
  `VERSTAG`.
