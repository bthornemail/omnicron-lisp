# MANIFEST — Omnicron-Lisp

## Repository Identity

```text
name: omnicron-lisp
path: /home/main/omi/omnicron-lisp
role: readable declaration and lowering surface
authority: omnicron-canon
inheritance: omi-lisp
```

## Component Manifest

### Core Types

| Component | Source | Status |
|---|---|---|
| OmnicronLisp | defined | proposed |
| OmnicronAst | defined | proposed |
| OmnicronLowering | defined | proposed |

### Inherited Components

| Component | Source Repo | Source Path | Status |
|---|---|---|---|
| NULL | omi-lisp | include/omi_lisp.h | implemented |
| PAIR | omi-lisp | include/omi_lisp.h | implemented |
| CAR | omi-lisp | include/omi_lisp.h | implemented |
| CDR | omi-lisp | include/omi_lisp.h | implemented |
| SP boundary | omi-lisp | include/omi_lisp.h | implemented |

### Extended Components

| Component | Base | Extension | Status |
|---|---|---|---|
| scope form | new | (scope fs gs rs us) | proposed |
| codec form | new | (codec profile) | proposed |
| cell form | new | (cell scope codec) | proposed |
| cobs-cons form | new | (cobs-cons payload continuation) | proposed |
| project form | new | (project mask candidate) | proposed |
| activate form | new | (activate state) | proposed |

## File Manifest

```text
README.md          — repository overview
REBUILD.md         — rebuild policy
MANIFEST.md        — this file
AGENTS.md          — agent rules
SPEC.md            — specification
GRAMMAR.md         — grammar definition
LOWERING.md        — lowering rules
MIGRATION.md       — component migration inventory
TEST_PLAN.md       — test strategy
include/           — public headers
src/               — implementation
tests/             — test suite
programs/          — test programs
_archive/          — historical material
```

## Dependency Chain

```text
omi-canon
    ↓
omi-lisp
    ↓
omnicron-canon
    ↓
omnicron-lisp
```