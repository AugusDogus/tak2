#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopString(void*, void*, S32*);
float ts_PopFloat(void*, void*);
char* fn_801D5A28(const char*);                  // object by name
}
struct Target { char pad[8]; S32 state; Vec3f pos; };
struct TargetList { char pad[8]; S32 count; char pad2[0x30]; GP(Target) items; };

static inline void Aim(TargetList* l, const Vec3f& p) {
    int i = 0;
    if (i < l->count) {
        l->items[i].state = 0;
        l->items[i].pos = p;
    }
}

// Script: point the object named by arg0 at the second point (args 5-7) and the one named by
// arg1 at the first (args 2-4).
extern "C" void WoodyBridge__SetRopes(char* a, void* b) {
    int own1, own2;
    char* name1 = ts_PopString(a, b, &own1);
    char* name2 = ts_PopString(a, b, &own2);
    Vec3f p1;
    Vec3f* pp = &p1;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    Vec3f p2;
    p2.x = ts_PopFloat(a, b);
    p2.y = ts_PopFloat(a, b);
    p2.z = ts_PopFloat(a, b);
    char* o = fn_801D5A28(name1);
    if (o) Aim(&F(TargetList, o, 0x40c), p2);
    o = fn_801D5A28(name2);
    if (o) Aim(&F(TargetList, o, 0x40c), p1);
    if (own1 && name1) delete[] name1;
    if (own2 && name2) delete[] name2;
}
