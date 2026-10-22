// ppcdiff-run: --sane PPC_POKE=a1+0x148=0 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_POKE=a1+0x148=0 PPC_RET=fn_80293088=0
// ppcdiff-run: --sane PPC_POKE=a1+0x148=1,a1+0x164=1,a1+0x180=0 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92100000 PPC_POKE=0x92100148=0,0x92100000=0x92200000,0x92200080=0x92300000,0x923000f0=0x92400000,0x92400008=0x00006600 PPC_RET=fn_80293088=0x92000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92100000 PPC_POKE=0x92100148=0,0x92100000=0x92200000,0x92200080=0x92300000,0x923000f0=0x92400000,0x92400008=0x00006601 PPC_RET=fn_80293088=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_80364AF4[];              // effect name
Vec3f fn_8023BE98(char*, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)    // out a1=3   node position
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3
void fn_80294BF0(void*);
}
struct Puff { GP(void) fx; F32 life; F32 height; Vec3f vel; GP(char) model; };   // 0x1c bytes
// Spawns a trail puff of the player state (s; owner at +0) in the first free of its 32 slots (+0x148); when all
// are used it only proceeds if forced, replacing slot 0. The effect starts at node +0x12c of the model +0x120;
// the slot keeps the model, the lifetime +0x4d0, a velocity along the owner's forward axis (matrix +0x40 row 2)
// times -0.1 (or 1 during animation 0x6600) with y = -0.2, and the owner's height (+0x38). Sets +0x4c8.
extern "C" void fn_8015C52C(char* s, int force)
{
    Puff* slots = (Puff*)(s + 0x148);
    S32 i = 0;
    while (slots[i].fx != 0) {
        i++;
        if (i > 0x1f) break;
    }
    if (i == 0x20) {
        if (force == 0) return;
        fn_80294BF0(slots[0].fx);
        i = 0;
        slots[0].fx = 0;
    }
    PORT_TEMP0(Vec3f, p);
    p = fn_8023BE98(F(GP(char), s, 0x120), F(U8, s, 0x12c));
    void* fx = fn_80293088(lbl_80364AF4, &p, 0, 0, 0, 0, 1, 0, -1);
    Puff* r = &slots[i];
    r->fx = fx;
    if (fx == 0) return;
    r->model = F(GP(char), s, 0x120);
    r->life = F(F32, s, 0x4d0);
    F32* m = (F32*)(F(GP(char), s, 0) + 0x40);
    r->vel.x = m[6]; r->vel.y = m[7]; r->vel.z = m[8];
    float k = -0.1f;
    if (F(S16, F(GP(char), F(GP(char), F(GP(char), s, 0), 0x80), 0xf0), 0xa) == 0x6600) k = 1.0f;
    r->vel.x = r->vel.x * k;
    r->vel.z = r->vel.z * k;
    r->vel.y = -0.2f;
    r->height = F(F32, F(GP(char), s, 0), 0x38);
    F(S32, s, 0x4c8) = 1;
}
