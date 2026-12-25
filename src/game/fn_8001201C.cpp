#include "port/types.h"
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void Pickup__GetHitResponseData(int id, void* obj, Vec3f* pos, Vec3f* v, GP(S32)* state);  // entity lookup
}

// Script (id): entity id, its position and its second vector.
extern "C" void Simple__GetPickupHitMessageInfo(char* a, void* b) {
    int id = ts_PopInt(a, b);
    Vec3f pos, v;
    int obj = 0;
    S32* state;
    Vec3f* pp = &pos;
    Pickup__GetHitResponseData(id, &obj, pp, &v, &state);
    ts_PushInt(a, b, obj);
    ts_PushFloat(a, b, pp->x);
    ts_PushFloat(a, b, pp->y);
    ts_PushFloat(a, b, pp->z);
    ts_PushFloat(a, b, v.x);
    ts_PushFloat(a, b, v.y);
    ts_PushFloat(a, b, v.z);
}
