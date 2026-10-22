#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
void fn_8009B4C0(int id, void* obj, Vec3f* pos, Vec3f* v, GP(S32)* state);  // entity lookup
}

// Script (id, on): set entity id's state word to (on != 0).
extern "C" void fn_8001213C(char* a, void* b) {
    int id = fn_802AB650(a, b);
    int on = 1;
    if (!fn_802AB650(a, b)) on = 0;
    Vec3f pos, v;
    int obj = 0;
    S32* state;
    fn_8009B4C0(id, &obj, &pos, &v, &state);
    *state = on;
}
