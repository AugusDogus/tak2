#include "port/types.h"
extern "C" {
int ts_PopInt(void*, void*);
void Simple__GetWeaponHitInfo(int id, void* rec, void* p2, void* p3, void* pos, void* v1, void* v2, void* p7);  // record lookup
}

// Script (id, value): store value in record id's state word.
extern "C" void Simple__SetWeaponHitResponse(char* a, void* b) {
    int id = ts_PopInt(a, b);
    int v = ts_PopInt(a, b);
    S32* state = 0;
    Simple__GetWeaponHitInfo(id, 0, &state, 0, 0, 0, 0, 0);
    if (state) *state = v;
}
