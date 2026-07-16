# GRAMMAR — Omnicron-Lisp

## Grammar Definition

This document defines the grammar for Omnicron-Lisp.

## 1. Lexical Grammar

### 1.1 Tokens

```text
LPAREN     — (
RPAREN     — )
DOT        — .
SYMBOL     — [a-zA-Z0-9_\-]+
NUMBER     — [0-9]+
BINNUM     — #b[01]+
```

### 1.2 Whitespace

```text
SPACE      — ' '
TAB        — '\t'
NEWLINE    — '\n'
```

### 1.3 Comments

```text
; comment   — until end of line
```

## 2. Syntax Grammar

### 2.1 Expressions

```text
expr       → atom
            | list
            | dotted_pair

atom       → SYMBOL
            | NUMBER
            | BINNUM

list       → '(' expr* ')'

dotted_pair → '(' expr+ '.' expr ')'
```

### 2.2 Special Forms

```text
scope      → '(' 'scope' expr expr expr expr ')'
codec      → '(' 'codec' SYMBOL ')'
cell       → '(' 'cell' expr expr ')'
cobs-cons  → '(' 'cobs-cons' expr expr ')'
project    → '(' 'project' expr expr ')'
activate   → '(' 'activate' expr ')'
```

## 3. Concrete Syntax

### 3.1 Scope

```lisp
(scope 1 0 1 0)
```

### 3.2 Codec

```lisp
(codec miquel-844)
```

### 3.3 Cell

```lisp
(cell (scope 1 0 1 0) (codec miquel-844))
```

### 3.4 COBS-CONS

```lisp
(cobs-cons payload continuation)
```

### 3.5 Project

```lisp
(project #b1110 candidate)
```

### 3.6 Activate

```lisp
(activate unresolved)
```

## 4. Ambiguity

```text
The grammar is unambiguous.
Special forms are identified by their leading symbol.
```

## 5. Validity

```text
(scope ...) requires exactly 4 expressions
(codec ...) requires exactly 1 symbol
(cell ...) requires exactly 2 expressions
```