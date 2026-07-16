# MIGRATION — Omnicron-Lisp

## Component Migration Inventory

This document tracks every component migrated from OMI-Lisp to Omnicron-Lisp.

## Migration Policy

Every ported component must carry provenance:

```yaml
component:
  source_repo: <source>
  source_path: <path>
  source_commit: <commit>
  target_repo: omnicron-lisp
  target_path: <path>

migration:
  mode: inherited | wrapped | extended | rewritten | excluded
  preserves: <list of preserved behaviors>
  adds: <list of added behaviors>

status:
  source: <implemented | defined_model | proposed>
  target: <implemented | defined_model | proposed>
```

## Migration Modes

```text
inherited  — copied without change
wrapped    — copied with access control or indirection
extended   — copied and augmented with new fields or behavior
rewritten  — completely rewritten
excluded   — explicitly not ported
```

## Component Inventory

### 1. NULL

```yaml
component_id: omi-lisp.null
source:
  repository: omi-lisp
  path: include/omi_lisp.h
  commit: TBD

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: inherited
  preserves:
    - null boundary semantics
  adds: []

status:
  source: implemented
  target: proposed
```

### 2. PAIR

```yaml
component_id: omi-lisp.pair
source:
  repository: omi-lisp
  path: include/omi_lisp.h
  commit: TBD

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: inherited
  preserves:
    - CONS pair semantics
  adds: []

status:
  source: implemented
  target: proposed
```

### 3. CAR

```yaml
component_id: omi-lisp.car
source:
  repository: omi-lisp
  path: include/omi_lisp.h
  commit: TBD

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: inherited
  preserves:
    - first element extraction
  adds: []

status:
  source: implemented
  target: proposed
```

### 4. CDR

```yaml
component_id: omi-lisp.cdr
source:
  repository: omi-lisp
  path: include/omi_lisp.h
  commit: TBD

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: inherited
  preserves:
    - second element extraction
  adds: []

status:
  source: implemented
  target: proposed
```

### 5. SP Boundary

```yaml
component_id: omi-lisp.sp-boundary
source:
  repository: omi-lisp
  path: include/omi_lisp.h
  commit: TBD

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: inherited
  preserves:
    - dot notation after SP
  adds: []

status:
  source: implemented
  target: proposed
```

## New Components

### 6. Scope Form

```yaml
component_id: omnicron-lisp.scope
source:
  repository: new
  path: include/omnicron_lisp.h

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: new
  preserves: []
  adds:
    - (scope fs gs rs us)

status:
  source: N/A
  target: proposed
```

### 7. Codec Form

```yaml
component_id: omnicron-lisp.codec
source:
  repository: new
  path: include/omnicron_lisp.h

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: new
  preserves: []
  adds:
    - (codec profile)

status:
  source: N/A
  target: proposed
```

### 8. Cell Form

```yaml
component_id: omnicron-lisp.cell
source:
  repository: new
  path: include/omnicron_lisp.h

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: new
  preserves: []
  adds:
    - (cell scope codec)

status:
  source: N/A
  target: proposed
```

### 9. COBS-CONS Form

```yaml
component_id: omnicron-lisp.cobs-cons
source:
  repository: new
  path: include/omnicron_lisp.h

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: new
  preserves: []
  adds:
    - (cobs-cons payload continuation)

status:
  source: N/A
  target: proposed
```

### 10. Project Form

```yaml
component_id: omnicron-lisp.project
source:
  repository: new
  path: include/omnicron_lisp.h

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: new
  preserves: []
  adds:
    - (project mask candidate)

status:
  source: N/A
  target: proposed
```

### 11. Activate Form

```yaml
component_id: omnicron-lisp.activate
source:
  repository: new
  path: include/omnicron_lisp.h

target:
  repository: omnicron-lisp
  path: include/omnicron_lisp.h

migration:
  mode: new
  preserves: []
  adds:
    - (activate state)

status:
  source: N/A
  target: proposed
```

## Excluded Components

```text
validation logic  — belongs downstream
receipt logic     — belongs downstream
projection logic  — belongs in separate module
```

## Excluded Sources

```yaml
excluded_sources:
  - path: /home/main/omi/omnicron
    reason: inactive experimental repository; not part of current extension
  - path: /root/omnicron
    reason: legacy external tree; not part of current extension
```