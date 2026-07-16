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

static int scope_is_binary(const OmnicronLispScope* scope) {
    return scope &&
           scope->fs <= 1 &&
           scope->gs <= 1 &&
           scope->rs <= 1 &&
           scope->us <= 1;
}

OmnicronLispCandidate omnicron_lisp_lower_scope(
    const OmnicronLispScope* scope,
    int sp_seen
) {
    OmnicronLispCandidate c;
    c.kind = OMNICRON_LISP_FORM_SCOPE;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!scope) return c;
    if (!sp_seen) return c;
    if (!scope_is_binary(scope)) return c;
    
    c.value.scope = *scope;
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
    c.kind = OMNICRON_LISP_FORM_CODEC;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!sp_seen) return c;
    if (profile < OMNICRON_CODEC_NONE || profile > OMNICRON_CODEC_COBS_CONS) {
        return c;
    }
    
    c.value.codec = profile;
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
    c.kind = OMNICRON_LISP_FORM_CELL;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!sp_seen) return c;
    if (scope > 0x0F) return c;
    
    c.value.cell = scope;
    c.is_candidate = 1;
    return c;
}

/* ------------------------------------------------------------------ */
/* Activate form lowering                                             */
/* ------------------------------------------------------------------ */

OmnicronLispCandidate omnicron_lisp_lower_activate(
    OmnicronActivationRequest request,
    int sp_seen
) {
    OmnicronLispCandidate c;
    c.kind = OMNICRON_LISP_FORM_ACTIVATE;
    c.root = omnicron_lisp_null();
    c.is_candidate = 0;
    c.accepted = 0;
    c.validated = 0;
    c.receipted = 0;
    
    if (!sp_seen) return c;
    if (request < OMNICRON_ACTIVATION_REQUEST_INVALID || 
        request > OMNICRON_ACTIVATION_REQUEST_POSITIVE) {
        return c;
    }
    
    c.value.activation = request;
    c.is_candidate = 1;
    return c;
}
