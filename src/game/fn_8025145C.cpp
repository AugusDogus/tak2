#include "port/types.h"
extern "C" { void CollisionVolumeSet__Destroy(void* p, int a); int MemFree(void* p); void* fn_802C3650(void* p, void* a, int n); void* MemAlloc(int n, int a); }
struct T { char d[0x18]; };
struct O { char pad[0x160]; GP(void) p160; GP(void) p164; GP(void) p168; S32 c16c, c170; };
extern "C" void fn_8025145C(O* o, int n) {
    if (o->p160) CollisionVolumeSet__Destroy(o->p160, 3);
    if (o->p164) MemFree(o->p164);
    if (o->p168) MemFree(o->p168);
    o->p160 = fn_802C3650(new T, (char*)o + 0x138, n);
    o->p164 = MemAlloc(n * 4, 8);
    o->p168 = MemAlloc(n * 12, 8);
    o->c170 = 0;
    o->c16c = 0;
}
