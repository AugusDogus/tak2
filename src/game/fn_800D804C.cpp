#include "port/types.h"
// ppcdiff-plain: off the entry count is random; the runs set it
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=3,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92100030=0x92220000 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=3,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92100030=0x92220000 PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=3,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92100030=0x92220000,0x92200928=1,0x92100004=1,0x92200934=2,0x92100008=2,0x9210000c=4,0x92100014=0xc61c4000,0x92210928=1,0x9210001c=1,0x92210934=2,0x92100020=2,0x92100024=1,0x9210002c=0xc61c4000,0x92220928=1,0x92100034=1,0x92220934=2,0x92100038=2,0x9210003c=0xffffffff
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=2,0x92000004=0x92100000,0x92100000=0x92200000,0x92100018=0x92210000,0x92200928=1,0x92100004=1,0x92200934=2,0x92100008=2,0x9210000c=4,0x92100014=0x461c4000,0x92210928=1,0x9210001c=1,0x92210934=3,0x92100020=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B65C8(char*, int);            // set state
void fn_800D8298(char*, int);            // entry changed (empty in this build)
char* fn_80118788(Vec3f*);               // in a1=3   nearest player
}
static inline void Copy3(char* d, char* s)
{
    U32 x = F(U32, s, 0), z = F(U32, s, 8), y = F(U32, s, 4);
    F(U32, d, 0) = x; F(U32, d, 8) = z; F(U32, d, 4) = y;
}
// Once per frame, the creature group manager (g) refreshes four attack points around the player nearest the
// origin (2 units before/behind in z, +0x1c/+0x28, and left/right in x, +0x34/+0x40) and tracks its members
// (0x18-byte entries at +4, count +8: creature, last state, last phase, queued state, since, due): a state or
// phase change is recorded, and a queued state whose time has come is applied.
extern "C" void fn_800D804C(char* g)
{
    float now = lbl_803D527C[0];
    if (OLe(now, F(F32, g, 0x6c)) && OGe(now, F(F32, g, 0x6c))) return;
    F(F32, g, 0x6c) = now;
    PORT_TEMP(Vec3f, org)(0.0f, 0.0f, 0.0f);
    char* t = fn_80118788(&org);
    Copy3(g + 0x1c, t + 0x34);
    Copy3(g + 0x28, t + 0x34);
    Copy3(g + 0x34, t + 0x34);
    Copy3(g + 0x40, t + 0x34);
    F(F32, g, 0x24) = F(F32, g, 0x24) - 2.0f;
    F(F32, g, 0x30) = F(F32, g, 0x30) + 2.0f;
    float l = F(F32, g, 0x34) - 2.0f, r = F(F32, g, 0x40) + 2.0f;
    F(F32, g, 0x34) = l;
    F(F32, g, 0x40) = r;
    for (S32 i = 0; i < F(S32, g, 8); i++) {
        char* base = F(GP(char), g, 4);
        char* e = base + i * 0x18;
        char* obj = F(GP(char), e, 0);
        S32 st = F(S32, obj, 0x928);
        if (st != F(S32, e, 4)) {
            F(S32, e, 4) = st;
            F(F32, e, 0x10) = lbl_803D527C[0];
            F(S32, e, 8) = F(S32, F(GP(char), base, i * 0x18), 0x934);
            fn_800D8298(g, i);
        } else if (F(S32, obj, 0x934) != F(S32, e, 8)) {
            F(S32, e, 8) = F(S32, obj, 0x934);
            fn_800D8298(g, i);
        } else if (F(S32, e, 0xc) != -1 && !OGt(F(F32, e, 0x14), lbl_803D527C[0])) {
            if (st != F(S32, e, 0xc)) {
                fn_800B65C8(obj, F(S32, e, 0xc));
                F(S32, e, 4) = F(S32, e, 0xc);
                F(F32, e, 0x10) = lbl_803D527C[0];
                F(S32, e, 8) = F(S32, F(GP(char), base, i * 0x18), 0x934);
                fn_800D8298(g, i);
            } else {
                fn_800D8298(g, i);
            }
            F(S32, e, 0xc) = -1;
            F(F32, e, 0x14) = -1.0f;
        }
    }
}
