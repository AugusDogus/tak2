// ppcdiff-run: --sane PPC_POKE=a1+0x630=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000630=0,a2+0=0x100,0x803C5CFC=0x100,0x803C5D00=0xff00,0x9200008c=1,0x92000090=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000630=0,a2+0=0x100,0x803C5CFC=0x100,0x803C5D00=0xff00,0x9200008c=0,0x92000080=0x92100000,0x92100000=0x00010000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000630=0,a2+0=0x100,0x803C5CFC=0x100,0x803C5D00=0xff00,0x9200008c=0,0x92000080=0x92100000,0x92100000=0,0x920005e0=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000630=0,a2+0=0x100,0x803C5CFC=0x100,0x803C5D00=0xff00,0x9200008c=0,0x92000080=0x92100000,0x92100000=0,0x920005e0=0,0x920005dc=0x92200000,0x92200008=0,0x803C5D1C=0x100,0x803C5D20=0xff00,a2+0x1fc=9
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000630=0,a2+0=0x100,0x803C5CFC=0x100,0x803C5D00=0xff00,0x9200008c=0,0x92000080=0x92100000,0x92100000=0,0x920005e0=0,0x920005dc=0x92200000,0x92200008=0x40,0x92000618=0 PPC_RET=fn_8009B394=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000630=0,a2+0=0x100,0x803C5CFC=0x100,0x803C5D00=0xff00,0x9200008c=0,0x92000080=0x92100000,0x92100000=0,0x920005e0=0,0x920005dc=0x92200000,0x92200008=0x40,0x92000618=0 PPC_RET=fn_8009B394=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92300000 PPC_POKE=0x92000630=0,0x92300000=0x100,0x803C5CFC=0x100,0x803C5D00=0xff00,0x9200008c=0,0x92000080=0x92100000,0x92100000=0,0x920005e0=0,0x920005dc=0x92200000,0x92200008=0x40,0x92000618=0x92300000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern U32 lbl_803C5CFC[2];              // class id / mask (actors)
extern U32 lbl_803C5D1C[2];              // class id / mask (players)
void fn_8009AF54(char* p, char* who);    // collected by
int fn_8009B394(char*, char*, Vec3f*, Vec3f*);   // in a3=3 a4=3   contact from above?
void fn_8009BA50(char*, int);            // bounce off
void fn_801E84A4(char*, char*, void*);   // base contact handling
}
// Contact of a pickup (s) with `other`: ignored while its timer +0x630 runs, for non-actors, when spent (+0x8c with
// no uses left, +0x90), hidden (model +0x80 bit 0 of +2), collected (+0x5e0) or coming from its own thrower
// (+0x618). A player (class lbl_803C5D1C) in state 9 touching a bounceable kind (+0x5dc bit 0x40 clear) just
// bounces it; otherwise a contact from above hands the pickup over.
extern "C" void fn_8009B22C(char* s, char* other, void* ctx)
{
    if (OGt(F(F32, s, 0x630), 0.0f)) return;
    U32 id = F(U32, other, 0);
    if ((id & lbl_803C5CFC[1]) != lbl_803C5CFC[0]) return;
    if (F(S32, s, 0x8c) != 0 && F(S32, s, 0x90) <= 0) return;
    if (F(U16, F(GP(char), s, 0x80), 2) & 1) return;
    if (F(S32, s, 0x5e0) != 0) return;
    if ((F(U32, F(GP(char), s, 0x5dc), 8) & 0x40) == 0 && other != 0 && (id & lbl_803C5D1C[1]) == lbl_803C5D1C[0] &&
        F(S32, other, 0x1fc) == 9) {
        fn_8009BA50(s, 1);
        return;
    }
    if (F(GP(char), s, 0x618) != 0 && other == F(GP(char), s, 0x618)) return;
    Vec3f up;
    up.x = 0.0f; up.y = 1.0f; up.z = 0.0f;
    if (fn_8009B394(s, other, (Vec3f*)(s + 0x34), &up) == 1) {
        fn_801E84A4(s, other, ctx);
        fn_8009AF54(s, other);
    }
}
