# AGENTS — Omnicron-Lisp

## What This Repo Is

This is the readable declaration and lowering surface for the Omnicron system.

It extends OMI-Lisp with epistemic forms.

It proposes candidates, not accepted state.

## Repo Structure

- `include/` — public type definitions
- `src/` — implementation
- `tests/` — test suite
- `programs/` — test programs
- `_archive/` — historical material

## Key Conventions

- Non-authority defaults: candidates are not accepted
- Inherited forms: NULL, PAIR, CAR, CDR
- New forms: scope, codec, cell, cobs-cons, project, activate
- Canonical notation: `omi---imo?O_o`

## Authority Rules

### Non-Authority

```text
parsing is not validation
lowering is not acceptance
candidates are not accepted state
projection is not receipt
```

### Inherited Authority

```text
OMI-Lisp provides the base language
omnicron-canon provides the extension authority
```

### What to Be Careful About

- Do not treat parsing as validation
- Do not treat lowering as acceptance
- Do not treat candidates as accepted state
- Do not implement validation logic (belongs downstream)
- Do not implement receipt logic (belongs downstream)

## Modifying This Repo

Changes require:

```text
clear authority justification
consistency check with omnicron-canon
verification that non-authority defaults are preserved
```