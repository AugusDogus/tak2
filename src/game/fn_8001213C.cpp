#include "port/types.h"
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
void Pickup__GetHitResponseData(int id, void* obj, Vec3f* pos, Vec3f* v, GP(S32)* state);  // entity lookup
}

// Script (id, on): set entity id's state word to (on != 0).
extern "C" void Simple__SetPickupHitResponse(char* a, void* b) {
    int id = ts_PopInt(a, b);
    int on = 1;
    if (!ts_PopInt(a, b)) on = 0;
    Vec3f pos, v;
    int obj = 0;
    S32* state;
    Pickup__GetHitResponseData(id, &obj, &pos, &v, &state);
    *state = on;
}
