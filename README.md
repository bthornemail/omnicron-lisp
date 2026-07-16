# Omnicron-Lisp

Readable declaration and lowering surface for COBS-CONS epistemic structures.

## Role

Omnicron-Lisp extends OMI-Lisp as a readable declaration profile.

It proposes encoded epistemic candidates.

It does not validate, accept, or receipt them.

## Inheritance

```text
omi-lisp
    ↓
omnicron-lisp
```

Inherited from OMI-Lisp:

```text
NULL
PAIR
CAR
CDR
dot notation after SP
candidate authority flags
```

## New Forms

```text
scope
codec
cell
cobs-cons
project
activate
```

## Repository Structure

```
omnicron-lisp/
├── README.md
├── REBUILD.md
├── MANIFEST.md
├── AGENTS.md
├── SPEC.md
├── GRAMMAR.md
├── LOWERING.md
├── MIGRATION.md
├── TEST_PLAN.md
├── include/
├── src/
├── tests/
│   ├── fixtures/
│   ├── golden/
│   └── negative/
├── programs/
└── _archive/
```

## Canonical Lock

```text
Omnicron-Lisp extends OMI-Lisp as a readable declaration profile.

It proposes encoded epistemic candidates.

It does not validate, accept, or receipt them.

accepted  = 0
validated = 0
receipted = 0
```