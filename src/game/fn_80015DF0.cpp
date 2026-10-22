#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
// 0.0f: defined here (non-const so the loads stay as in the original) because the unit owns this 4-byte .rodata
// slot between two other units' pools; a leftover auto split of 4 bytes is stripped by mwld.
extern "C" float lbl_8034671C[1] __attribute__((section(".rodata"))) = { 0.0f };
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_801CA6EC(void*, int, void*, void*, void*);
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
extern "C" void fn_80015DF0(char* a, void* b) {
    SoundMsg m;
    SoundMsg* pm = &m;
    m.pos.x = fn_802AB6B8(a, b);
    pm->pos.y = fn_802AB6B8(a, b);
    pm->pos.z = fn_802AB6B8(a, b);
    m.a = fn_802AB6B8(a, b);
    m.b2 = fn_802AB6B8(a, b);
    m.c = fn_802AB6B8(a, b);
    m.id = fn_802AB650(a, b);
    m.d = fn_802AB6B8(a, b);
    m.zero = 0;
    m.f = m.e = lbl_8034671C[0];
    fn_801CA6EC(lbl_803D5340, 0x200c6, pm, a, 0);
}
