#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_801C0BD0(const char*, char*, char*, float, float); extern "C" void fn_801C0E70(char*); extern "C" void fn_801C0C2C(const char*, char*, int, float, float); extern "C" void fn_8026491C(int, int, float);
struct Info { S32 pad; S32 level; };
struct Glob { char pad[0x3a0]; GP(Info) info; };
struct Cata { char pad0[0x34]; char pos[0x2ae0 - 0x34]; F32 tension; char pad1[0x2af8 - 0x2ae4]; S32 sfx; S32 padc; S32 loop; char pad2[0x2b48 - 0x2b04]; S32 latched; F32 pitch; };
extern "C" int fn_800E6F0C(Cata* p) {
    if (!p->latched) {
        float dt = lbl_803D5278[0];
        float d = p->tension - 0.2f;
        float k = dt * 2.5f;
        p->tension -= d * k;
        if (((Glob*)lbl_80404F64)->info->level != 0x25) {
            if (!p->loop) fn_801C0BD0("cata_clik_1", (char*)p, (char*)&p->loop, 1.0f, 0.0f);
            if (!(p->tension > 0.25f)) {
                p->tension = 0.25f;
                p->latched = 1;
                fn_801C0E70((char*)&p->loop);
                fn_801C0C2C("cata_latch2", p->pos, 0, 0.9f, 0.0f);
                p->pitch = 0.0f;
            } else {
                p->pitch = 8.0f - p->tension * 8.0f;
                fn_8026491C(p->sfx, p->loop, p->pitch);
            }
        }
    }
    return p->latched;
}
