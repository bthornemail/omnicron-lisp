# TEST_PLAN — Omnicron-Lisp

## Test Strategy

This document defines the test strategy for Omnicron-Lisp.

## 1. Test Levels

### Level 1: Parsing

```text
test_parse.c — parse Omnicron-Lisp source
```

### Level 2: AST

```text
test_ast.c — produce typed AST
```

### Level 3: Lowering

```text
test_lowering.c — lower AST to ISA operations
```

## 2. Required Tests

### 2.1 Parsing Tests

```text
test_parse_scope
  verify (scope 1 0 1 0) parses correctly

test_parse_codec
  verify (codec miquel-844) parses correctly

test_parse_cell
  verify (cell scope codec) parses correctly

test_parse_cobs_cons
  verify (cobs-cons payload continuation) parses correctly

test_parse_project
  verify (project mask candidate) parses correctly

test_parse_activate
  verify (activate state) parses correctly
```

### 2.2 AST Tests

```text
test_ast_scope
  verify scope produces typed AST node

test_ast_codec
  verify codec produces typed AST node

test_ast_cell
  verify cell produces typed AST node

test_ast_cobs_cons
  verify cobs-cons produces typed AST node

test_ast_project
  verify project produces typed AST node

test_ast_activate
  verify activate produces typed AST node
```

### 2.3 Lowering Tests

```text
test_lower_scope
  verify scope lowers to SCOPE_PACK

test_lower_codec
  verify codec lowers to encoder function

test_lower_cell
  verify cell lowers to encode operation

test_lower_cobs_cons
  verify cobs-cons lowers to COBS_ENCODE + CONS_LINK

test_lower_project
  verify project lowers to mask application

test_lower_activate
  verify activate lowers to ACTIVATE3
```

## 3. Test Vectors

### 3.1 Scope Vectors

```text
all 16 Scope4 values:
  (scope 0 0 0 0) through (scope 1 1 1 1)
```

### 3.2 Codec Vectors

```text
(codec hamming-743)
(codec miquel-844)
```

### 3.3 Cell Vectors

```text
(cell (scope 0 0 0 0) (codec miquel-844))
(cell (scope 1 0 1 0) (codec hamming-743))
```

## 4. Test Runner

```bash
make test
```

## 5. Success Criteria

```text
all tests pass
parsing is deterministic
lowering produces valid ISA operations
non-authority defaults preserved
```