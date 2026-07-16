/*
 * OMI Layer: adapter
 * Purpose: Omnicron-Lisp implementation — constructor-level lowering.
 * Authority: Non-authoritative declaration surface. Side-effect-free.
 *
 * Implements scope, codec, cell, and activate form lowering.
 * No parser, evaluator, validator, or receipt emitter.
 */

#include "omnicron_lisp.h"
#include <string.h>

/* ------------------------------------------------------------------ */
/* NULL node                                                          */
/* ------------------------------------------------------------------ */

static const OmnicronLispNode OMNICRON_LISP_NULL_NODE = {
    .kind = OMNICRON_LISP_NODE_NULL,
    .car = NULL,
    .cdr = NULL,
    .symbol = NULL
};

const OmnicronLispNode* omnicron_lisp_null(void) {
    return &OMNICRON_LISP_NULL_NODE;
}

/* ------------------------------------------------------------------ */
/* Pair node                                                          */
/* ------------------------------------------------------------------ */

OmnicronLispNode omnicron_lisp_pair(
    const OmnicronLispNode* car,
    const OmnicronLispNode* cdr
) {
    OmnicronLispNode node;
    node.kind = OMNICRON_LISP_NODE_PAIR;
    node.car = car;
    node.cdr = cdr;
    node.symbol = NULL;
    return node;
}

/* ------------------------------------------------------------------ */
/* Symbol node                                                        */
/* ------------------------------------------------------------------ */

OmnicronLispNode omnicron_lisp_symbol(const char* symbol) {
    OmnicronLispNode node;
    node.kind = OMNICRON_LISP_NODE_SYMBOL;
    node.car = NULL;
    node.cdr = NULL;
    node.symbol = symbol;
    return node;
}

/* ------------------------------------------------------------------ */
/* Candidate helpers                                                  */
/* ------------------------------------------------------------------ */

int omnicron_lisp_candidate_is_seed(const OmnicronLispCandidate* c) {
    if (!c || !c->root) return 0;
    if (c->root->kind != OMNICRON_LISP_NODE_PAIR) return 0;
    return (c->root->car == omnicron_lisp_null()) &&
           (c->root->cdr == omnicron_lisp_null());
}

/* ------------------------------------------------------------------ */
/* Scope form lowering                                                */
/* ------------------------------------------------------------------ */

OmnicronLispCandidate omnicron_lisp_lower_scope(
    const OmnicronLispScope* scope,
    int sp_seen
) {
    OmnicronLispCandidate c;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!scope) return c;
    if (!sp_seen) return c;
    
    c.is_candidate = 1;
    return c;
}

/* ------------------------------------------------------------------ */
/* Codec form lowering                                                */
/* ------------------------------------------------------------------ */

OmnicronLispCandidate omnicron_lisp_lower_codec(
    OmnicronCodecProfile profile,
    int sp_seen
) {
    OmnicronLispCandidate c;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!sp_seen) return c;
    if (profile < OMNICRON_CODEC_NONE || profile > OMNICRON_CODEC_COBS_CONS) {
        return c;
    }
    
    c.is_candidate = 1;
    return c;
}

/* ------------------------------------------------------------------ */
/* Cell form lowering                                                 */
/* ------------------------------------------------------------------ */

OmnicronLispCandidate omnicron_lisp_lower_cell(
    uint8_t scope,
    int sp_seen
) {
    OmnicronLispCandidate c;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!sp_seen) return c;
    if (scope > 0x0F) return c;
    
    c.is_candidate = 1;
    return c;
}

/* ------------------------------------------------------------------ */
/* Activate form lowering                                             */
/* ------------------------------------------------------------------ */

OmnicronLispCandidate omnicron_lisp_lower_activate(
    OmnicronActivationState state,
    int sp_seen
) {
    OmnicronLispCandidate c;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!sp_seen) return c;
    if (state < OMNICRON_ACTIVATION_NEGATIVE || 
        state > OMNICRON_ACTIVATION_POSITIVE) {
        return c;
    }
    
    c.is_candidate = 1;
    return c;
}
