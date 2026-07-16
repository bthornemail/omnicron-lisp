# REBUILD — Omnicron-Lisp

## Rebuild Policy

This document defines the rebuild policy for Omnicron-Lisp.

## 1. Rebuild Doctrine

```text
Do not migrate by moving files.
Meta-compile by changing targets.
```

## 2. Source of Truth

```text
omi-lisp
  provides the base language

omnicron-canon
  provides the extension authority

omnicron-lisp
  extends the base language with epistemic forms
```

## 3. Rebuild Process

### 3.1 Parse

```text
read Omnicron-Lisp source
produce typed AST
```

### 3.2 Lower

```text
lower AST to Omnicron-ISA operations
emit non-authoritative candidates
```

### 3.3 Verify

```text
check authority boundaries
verify non-authority defaults
run conformance vectors
```

## 4. Rebuild Targets

```text
make parse     — parse source to AST
make lower     — lower AST to ISA operations
make verify    — verify authority boundaries
make test      — run test suite
make all       — all of the above
```

## 5. Rebuild Invariants

```text
parse(lower(source)) = source
lower(parse(ast)) = ast
```

## 6. Non-Authority

```text
rebuild is not validation
parsing is not acceptance
lowering is not receipt
```