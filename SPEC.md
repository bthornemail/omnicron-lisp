# SPEC — Omnicron-Lisp

## Specification

This document defines the complete specification for Omnicron-Lisp.

## 1. Overview

Omnicron-Lisp is a readable declaration profile over OMI-Lisp.

It extends OMI-Lisp with epistemic forms.

It proposes encoded epistemic candidates.

## 2. Inherited Forms

### 2.1 NULL

```lisp
NULL
```

The null boundary.

### 2.2 PAIR

```lisp
(a . b)
```

Creates a CONS pair.

### 2.3 CAR

```lisp
(car pair)
```

Extracts the first element.

### 2.4 CDR

```lisp
(cdr pair)
```

Extracts the second element.

## 3. New Forms

### 3.1 Scope

```lisp
(scope fs gs rs us)
```

Declares a scope quartet.

Example:

```lisp
(scope 1 0 1 0)
```

### 3.2 Codec

```lisp
(codec profile)
```

Declares a codec profile.

Example:

```lisp
(codec miquel-844)
```

### 3.3 Cell

```lisp
(cell scope codec)
```

Declares an epistemic cell.

Example:

```lisp
(cell (scope 1 0 1 0) (codec miquel-844))
```

### 3.4 COBS-CONS

```lisp
(cobs-cons payload continuation)
```

Declares a COBS-CONS relation.

### 3.5 Project

```lisp
(project mask candidate)
```

Declares a projection.

### 3.6 Activate

```lisp
(activate state)
```

Declares an activation state.

## 4. Lowering

### 4.1 Lowering Rules

```text
(scope fs gs rs us)
  → SCOPE_PACK(fs, gs, rs, us)

(codec miquel-844)
  → M844_ENCODE

(cell scope codec)
  → encode(scope, codec)

(cobs-cons payload continuation)
  → COBS_ENCODE(payload) + CONS_LINK

(project mask candidate)
  → apply mask to candidate

(activate state)
  → ACTIVATE3
```

### 4.2 Non-Authority

```text
lowering is not validation
candidates are not accepted state
```