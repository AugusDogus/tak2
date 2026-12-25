#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char gEvents[];             // message dispatcher
// 0.0f: defined here (non-const so the loads stay as in the original) because the unit owns this 4-byte .rodata
// slot between two other units' pools; a leftover auto split of 4 bytes is stripped by mwld.
extern "C" float lbl_8034671C[1] __attribute__((section(".rodata"))) = { 0.0f };
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
void CEventDispatcher_Send(void*, int, void*, void*, void*);
}
struct SoundMsg {
    Vec3f pos;
    F32 c, a, b2, d;
    S32 id;
    S32 zero;
    F32 e, f;
};

// Script (x, y, z, a, b, c, id, d): broadcast message 0x200c6 with these values (from the script
// context itself).
extern "C" void AttackEnemyRadius(char* a, void* b) {
    SoundMsg m;
    SoundMsg* pm = &m;
    m.pos.x = ts_PopFloat(a, b);
    pm->pos.y = ts_PopFloat(a, b);
    pm->pos.z = ts_PopFloat(a, b);
    m.a = ts_PopFloat(a, b);
    m.b2 = ts_PopFloat(a, b);
    m.c = ts_PopFloat(a, b);
    m.id = ts_PopInt(a, b);
    m.d = ts_PopFloat(a, b);
    m.zero = 0;
    m.f = m.e = lbl_8034671C[0];
    CEventDispatcher_Send(gEvents, 0x200c6, pm, a, 0);
}
