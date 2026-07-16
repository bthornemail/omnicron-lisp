/*
 * OMI Layer: adapter
 * Purpose: Omnicron-Lisp readable syntax over OMI-Lisp.
 * Authority: Non-authoritative declaration surface. Side-effect-free.
 *
 * Extends OMI-Lisp with:
 *   - scope form (scope F G R U)
 *   - codec form (codec profile)
 *   - cell form (cell scope)
 *   - activate form (activate state)
 *
 * No parser, evaluator, validator, or receipt emitter.
 * All candidates are explicitly NOT accepted, NOT validated, NOT receipted.
 */

#ifndef OMNICRON_LISP_H
#define OMNICRON_LISP_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------------ */
/* Node kinds                                                         */
/* ------------------------------------------------------------------ */

typedef enum {
    OMNICRON_LISP_NODE_NULL,
    OMNICRON_LISP_NODE_PAIR,
    OMNICRON_LISP_NODE_SYMBOL
} OmnicronLispNodeKind;

/* ------------------------------------------------------------------ */
/* Node                                                               */
/* ------------------------------------------------------------------ */

typedef struct OmnicronLispNode OmnicronLispNode;

struct OmnicronLispNode {
    OmnicronLispNodeKind kind;
    const OmnicronLispNode* car;
    const OmnicronLispNode* cdr;
    const char* symbol;
};

/* ------------------------------------------------------------------ */
/* Candidate                                                          */
/* ------------------------------------------------------------------ */

typedef struct {
    const OmnicronLispNode* root;
    int is_candidate;
    int accepted;
    int validated;
    int receipted;
} OmnicronLispCandidate;

/* ------------------------------------------------------------------ */
/* Form kinds                                                         */
/* ------------------------------------------------------------------ */

typedef enum {
    OMNICRON_LISP_FORM_SCOPE,
    OMNICRON_LISP_FORM_CODEC,
    OMNICRON_LISP_FORM_CELL,
    OMNICRON_LISP_FORM_ACTIVATE
} OmnicronLispFormKind;

/* ------------------------------------------------------------------ */
/* Scope form                                                         */
/* ------------------------------------------------------------------ */

typedef struct {
    uint8_t fs;  /* source frame */
    uint8_t gs;  /* target frame */
    uint8_t rs;  /* relay frame */
    uint8_t us;  /* user frame */
} OmnicronLispScope;

/* Lower scope form into candidate */
OmnicronLispCandidate omnicron_lisp_lower_scope(
    const OmnicronLispScope* scope,
    int sp_seen
);

/* ------------------------------------------------------------------ */
/* Codec form                                                         */
/* ------------------------------------------------------------------ */

typedef enum {
    OMNICRON_CODEC_NONE     = 0,
    OMNICRON_CODEC_COBS     = 1,
    OMNICRON_CODEC_COBS_CONS = 2
} OmnicronCodecProfile;

/* Lower codec form into candidate */
OmnicronLispCandidate omnicron_lisp_lower_codec(
    OmnicronCodecProfile profile,
    int sp_seen
);

/* ------------------------------------------------------------------ */
/* Cell form                                                          */
/* ------------------------------------------------------------------ */

/* Lower cell form into candidate */
OmnicronLispCandidate omnicron_lisp_lower_cell(
    uint8_t scope,
    int sp_seen
);

/* ------------------------------------------------------------------ */
/* Activate form                                                      */
/* ------------------------------------------------------------------ */

typedef enum {
    OMNICRON_ACTIVATION_NEGATIVE = -1,
    OMNICRON_ACTIVATION_NONE     = 0,
    OMNICRON_ACTIVATION_POSITIVE = 1
} OmnicronActivationState;

/* Lower activate form into candidate */
OmnicronLispCandidate omnicron_lisp_lower_activate(
    OmnicronActivationState state,
    int sp_seen
);

/* ------------------------------------------------------------------ */
/* Node constructors                                                  */
/* ------------------------------------------------------------------ */

/* Returns the canonical NULL node */
const OmnicronLispNode* omnicron_lisp_null(void);

/* Builds a pair node */
OmnicronLispNode omnicron_lisp_pair(
    const OmnicronLispNode* car,
    const OmnicronLispNode* cdr
);

/* Builds a symbol node */
OmnicronLispNode omnicron_lisp_symbol(const char* symbol);

/* Returns non-zero if candidate is the seed (NULL . NULL) */
int omnicron_lisp_candidate_is_seed(const OmnicronLispCandidate* c);

#ifdef __cplusplus
}
#endif

#endif /* OMNICRON_LISP_H */
