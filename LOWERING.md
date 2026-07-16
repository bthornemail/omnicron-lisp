# LOWERING — Omnicron-Lisp

## Lowering Rules

This document defines the lowering rules for Omnicron-Lisp.

## 1. Lowering Overview

Lowering transforms Omnicron-Lisp AST into Omnicron-ISA operations.

It produces non-authoritative candidates.

## 2. Lowering Rules

### 2.1 Scope

```lisp
(scope fs gs rs us)
```

lowers to:

```text
SCOPE_PACK(fs, gs, rs, us)
→ Scope4
```

### 2.2 Codec

```lisp
(codec miquel-844)
```

lowers to:

```text
M844_ENCODE
→ encoder function
```

### 2.3 Cell

```lisp
(cell scope codec)
```

lowers to:

```text
encode(scope, codec)
→ encoded cell
```

### 2.4 COBS-CONS

```lisp
(cobs-cons payload continuation)
```

lowers to:

```text
COBS_ENCODE(payload)
CONS_LINK(encoded, continuation)
→ COBS-CONS pair
```

### 2.5 Project

```lisp
(project mask candidate)
```

lowers to:

```text
apply mask to candidate
→ projected candidate
```

### 2.6 Activate

```lisp
(activate state)
```

lowers to:

```text
ACTIVATE3
→ activation state
```

## 3. Lowering Invariants

```text
lower(parse(ast)) = ast
parse(lower(source)) = source
```

## 4. Non-Authority

```text
lowering is not validation
candidates are not accepted state
projection is not receipt
```