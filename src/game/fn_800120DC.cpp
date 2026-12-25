#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void Pickup__GetHitResponseData(int id, void* obj, Vec3f* pos, Vec3f* v, GP(S32)* state);  // entity lookup
}

// Script (id): field +0x5d4 of entity id.
extern "C" void Simple__GetPickupHitType(char* a, void* b) {
    int id = ts_PopInt(a, b);
    Vec3f pos, v;
    char* obj = 0;
    S32* state;
    Pickup__GetHitResponseData(id, &obj, &pos, &v, &state);
    ts_PushInt(a, b, F(int, obj, 0x5d4));
}
