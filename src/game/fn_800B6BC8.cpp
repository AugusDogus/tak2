// ppcdiff-run: --sane PPC_ARGS=a5=0x92000000 PPC_POKE=0x92000000=0x92000100,0x92000100=6
// ppcdiff-run: --sane PPC_ARGS=a5=0x92000000 PPC_POKE=0x92000000=0x92000100,0x92000100=1,a2+0=0x100,0x803C5E8C=0x100,0x803C5E90=0xff00
// ppcdiff-run: --sane PPC_ARGS=a5=0x92000000 PPC_POKE=0x92000000=0x92000100,0x92000100=1,a2+0=0x200,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00,a2+0x1e0=4
// ppcdiff-run: --sane PPC_ARGS=a5=0x92000000 PPC_POKE=0x92000000=0x92000100,0x92000100=1,a2+0=0x200,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00,a2+0x1e0=0x19
// ppcdiff-run: --sane PPC_ARGS=a5=0x92000000 PPC_POKE=0x92000000=0x92000100,0x92000100=1,a2+0=0x200,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00,a2+0x1e0=0x0a
// ppcdiff-run: --sane PPC_ARGS=a5=0x92000000 PPC_POKE=0x92000000=0x92000100,0x92000100=1,a2+0=0x200,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00,a2+0x1e0=0x10
// ppcdiff-run: --sane PPC_ARGS=a5=0x92000000 PPC_POKE=0x92000000=0x92000100,0x92000100=1,a2+0=0x300,0x803C5E8C=0x100,0x803C5E90=0xff00,0x803C5D5C=0x200,0x803C5D60=0xff00
// ppcdiff-plain: off the kind pointer chain (a5) is random
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5E8C[];              // class id / mask
extern TypeId lbl_803C5D5C[];              // class id / mask (hazard)
extern char* lbl_8040572C;               // camera table
void fn_80215348(float, float, float, float, float, void*, Vec3f*);   // in a2=3   camera shake
}
// Records a hit on the creature (s): kind (**kind) in +0xa50, the attacker (+0xa38) and its position (+0xa54),
// the hit point and direction (+0xa60, +0xa6c). Reaction flags: kind 6 clears all; an attacker of the first class
// knocks back (+0xa4c = 1, +0xa40 = 1); a hazard (+0xa3c = 1) takes its strength from its flags +0x1e0 (4 -> 4,
// 1 -> 1, 2 -> 2 with a camera shake at the creature) plus the bits 8 (+0xa44) and 0x10 (+0xa48); anything else
// is a plain hit (+0xa4c = 1).
static inline int IsType(char* o, TypeId* t) { return (F(U32, o, 0) & t->mask) == t->value; }
extern "C" void fn_800B6BC8(char* s, char* from, Vec3f* at, Vec3f* dir, char* kind)
{
    S32 k = F(S32, F(GP(char), kind, 0), 0);
    F(S32, s, 0xa50) = k;
    F(Vec3f, s, 0xa54) = F(Vec3f, from, 0x34);
    F(GP(char), s, 0xa38) = from;
    F(Vec3f, s, 0xa60) = *at;
    F(Vec3f, s, 0xa6c) = *dir;
    if (k == 6) {
        F(S32, s, 0xa40) = 0;
        F(S32, s, 0xa3c) = 0;
        F(S32, s, 0xa4c) = 0;
        F(S32, s, 0xa44) = 0;
        F(S32, s, 0xa48) = 0;
    } else if (IsType(from, lbl_803C5E8C)) {
        F(S32, s, 0xa40) = 1;
        F(S32, s, 0xa3c) = 0;
        F(S32, s, 0xa44) = 0;
        F(S32, s, 0xa4c) = 1;
        F(S32, s, 0xa48) = 0;
    } else if (IsType(from, lbl_803C5D5C)) {
        F(S32, s, 0xa40) = 0;
        F(S32, s, 0xa3c) = 1;
        U32 fl = F(U32, from, 0x1e0);
        if (fl & 4) {
            F(S32, s, 0xa4c) = 4;
        } else if (fl & 1) {
            F(S32, s, 0xa4c) = 1;
        } else if (fl & 2) {
            Vec3f p = F(Vec3f, s, 0x34);
            fn_80215348(0.5f, 0.25f, 20.0f, 2.0f, 10.0f, lbl_8040572C, &p);
            F(S32, s, 0xa4c) = 2;
        }
        if (F(U32, from, 0x1e0) & 8) F(S32, s, 0xa44) = 1; else F(S32, s, 0xa44) = 0;
        if (F(U32, from, 0x1e0) & 0x10) F(S32, s, 0xa48) = 1; else F(S32, s, 0xa48) = 0;
    } else {
        F(S32, s, 0xa40) = 0;
        F(S32, s, 0xa3c) = 0;
        F(S32, s, 0xa44) = 0;
        F(S32, s, 0xa4c) = 1;
        F(S32, s, 0xa48) = 0;
    }
}
