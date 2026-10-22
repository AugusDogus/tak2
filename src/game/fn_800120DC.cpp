#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8009B4C0(int id, void* obj, Vec3f* pos, Vec3f* v, GP(S32)* state);  // entity lookup
}

// Script (id): field +0x5d4 of entity id.
extern "C" void fn_800120DC(char* a, void* b) {
    int id = fn_802AB650(a, b);
    Vec3f pos, v;
    char* obj = 0;
    S32* state;
    fn_8009B4C0(id, &obj, &pos, &v, &state);
    fn_802AB564(a, b, F(int, obj, 0x5d4));
}
