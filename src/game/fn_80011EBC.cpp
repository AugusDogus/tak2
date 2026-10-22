#include "port/types.h"
extern "C" {
int fn_802AB650(void*, void*);
void fn_80207CA4(int id, void* rec, void* p2, void* p3, void* pos, void* v1, void* v2, void* p7);  // record lookup
}

// Script (id, value): store value in record id's state word.
extern "C" void fn_80011EBC(char* a, void* b) {
    int id = fn_802AB650(a, b);
    int v = fn_802AB650(a, b);
    S32* state = 0;
    fn_80207CA4(id, 0, &state, 0, 0, 0, 0, 0);
    if (state) *state = v;
}
