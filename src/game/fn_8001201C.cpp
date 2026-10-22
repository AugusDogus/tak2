#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_8009B4C0(int id, void* obj, Vec3f* pos, Vec3f* v, GP(S32)* state);  // entity lookup
}

// Script (id): entity id, its position and its second vector.
extern "C" void fn_8001201C(char* a, void* b) {
    int id = fn_802AB650(a, b);
    Vec3f pos, v;
    int obj = 0;
    S32* state;
    Vec3f* pp = &pos;
    fn_8009B4C0(id, &obj, pp, &v, &state);
    fn_802AB564(a, b, obj);
    fn_802AB5A4(a, b, pp->x);
    fn_802AB5A4(a, b, pp->y);
    fn_802AB5A4(a, b, pp->z);
    fn_802AB5A4(a, b, v.x);
    fn_802AB5A4(a, b, v.y);
    fn_802AB5A4(a, b, v.z);
}
