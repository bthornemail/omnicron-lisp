/*
 * OMI Layer: adapter
 * Purpose: Test scope form lowering.
 * Authority: Non-authoritative test surface.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "omnicron_lisp.h"

int main(void) {
    printf("=== test_scope_form ===\n");
    
    /* Test NULL node */
    const OmnicronLispNode* null = omnicron_lisp_null();
    assert(null->kind == OMNICRON_LISP_NODE_NULL);
    assert(null->car == NULL);
    assert(null->cdr == NULL);
    assert(null->symbol == NULL);
    printf("  null node: PASS\n");
    
    /* Test pair node */
    OmnicronLispNode pair = omnicron_lisp_pair(null, null);
    assert(pair.kind == OMNICRON_LISP_NODE_PAIR);
    assert(pair.car == null);
    assert(pair.cdr == null);
    assert(pair.symbol == NULL);
    printf("  pair node: PASS\n");
    
    /* Test symbol node */
    OmnicronLispNode sym = omnicron_lisp_symbol("test");
    assert(sym.kind == OMNICRON_LISP_NODE_SYMBOL);
    assert(sym.car == NULL);
    assert(sym.cdr == NULL);
    assert(sym.symbol != NULL);
    assert(strcmp(sym.symbol, "test") == 0);
    printf("  symbol node: PASS\n");
    
    /* Test seed detection */
    OmnicronLispCandidate seed;
    seed.root = &pair;
    seed.is_candidate = 1;
    seed.accepted = 0;
    seed.validated = 0;
    seed.receipted = 0;
    assert(omnicron_lisp_candidate_is_seed(&seed) == 1);
    printf("  seed detection: PASS\n");
    
    /* Test scope form with sp_seen=0 */
    OmnicronLispScope scope = { .fs = 1, .gs = 0, .rs = 1, .us = 0 };
    OmnicronLispCandidate c1 = omnicron_lisp_lower_scope(&scope, 0);
    assert(c1.is_candidate == 0);
    assert(c1.accepted == 0);
    assert(c1.validated == 0);
    assert(c1.receipted == 0);
    printf("  scope sp_seen=0: PASS\n");
    
    /* Test scope form with sp_seen=1 */
    OmnicronLispCandidate c2 = omnicron_lisp_lower_scope(&scope, 1);
    assert(c2.is_candidate == 1);
    assert(c2.kind == OMNICRON_LISP_FORM_SCOPE);
    assert(c2.value.scope.fs == 1);
    assert(c2.value.scope.gs == 0);
    assert(c2.value.scope.rs == 1);
    assert(c2.value.scope.us == 0);
    assert(c2.accepted == 0);
    assert(c2.validated == 0);
    assert(c2.receipted == 0);
    printf("  scope sp_seen=1: PASS\n");
    
    /* Test codec form */
    OmnicronLispCandidate c3 = omnicron_lisp_lower_codec(OMNICRON_CODEC_COBS, 1);
    assert(c3.is_candidate == 1);
    assert(c3.kind == OMNICRON_LISP_FORM_CODEC);
    assert(c3.value.codec == OMNICRON_CODEC_COBS);
    assert(c3.accepted == 0);
    assert(c3.validated == 0);
    assert(c3.receipted == 0);
    printf("  codec form: PASS\n");
    
    /* Test cell form */
    OmnicronLispCandidate c4 = omnicron_lisp_lower_cell(0x0A, 1);
    assert(c4.is_candidate == 1);
    assert(c4.kind == OMNICRON_LISP_FORM_CELL);
    assert(c4.value.cell == 0x0A);
    assert(c4.accepted == 0);
    assert(c4.validated == 0);
    assert(c4.receipted == 0);
    printf("  cell form: PASS\n");
    
    /* Test activate form */
    OmnicronLispCandidate c5 = omnicron_lisp_lower_activate(
        OMNICRON_ACTIVATION_REQUEST_POSITIVE, 1
    );
    assert(c5.is_candidate == 1);
    assert(c5.kind == OMNICRON_LISP_FORM_ACTIVATE);
    assert(c5.value.activation == OMNICRON_ACTIVATION_REQUEST_POSITIVE);
    assert(c5.accepted == 0);
    assert(c5.validated == 0);
    assert(c5.receipted == 0);
    printf("  activate form: PASS\n");
    
    /* Test null scope */
    OmnicronLispCandidate c6 = omnicron_lisp_lower_scope(NULL, 1);
    assert(c6.is_candidate == 0);
    printf("  null scope: PASS\n");
    
    /* Test invalid scope (non-binary) */
    OmnicronLispScope bad_scope = { .fs = 2, .gs = 0, .rs = 0, .us = 0 };
    OmnicronLispCandidate c7 = omnicron_lisp_lower_scope(&bad_scope, 1);
    assert(c7.is_candidate == 0);
    printf("  invalid scope (non-binary): PASS\n");
    
    /* Test valid binary scope */
    OmnicronLispScope valid_scope = { .fs = 1, .gs = 1, .rs = 0, .us = 1 };
    OmnicronLispCandidate c8 = omnicron_lisp_lower_scope(&valid_scope, 1);
    assert(c8.is_candidate == 1);
    printf("  valid binary scope: PASS\n");
    
    printf("=== ALL TESTS PASS ===\n");
    return 0;
}
