// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
struct E { F32 a, b, c, d, e; };
struct P { GP(char) pl; char p4[0x27f4]; F32 speed; };
extern "C" E lbl_803A2BEC[];
extern "C" GP(char) lbl_803A2F88[];
extern "C" GP(char) lbl_803A2F34[];
extern "C" void fn_801C0C2C(char*, char*, int, float, float);
extern "C" void fn_8013C8CC(P* p, int i)
{
    char* s;
    float f;
    if (p->speed >= 4.0f) {
        s = lbl_803A2F88[i];
        f = lbl_803A2BEC[i].c;
    } else {
        s = lbl_803A2F34[i];
        f = lbl_803A2BEC[i].b;
    }
    if (s) fn_801C0C2C(s, p->pl + 0x34, 0, f, 0.0f);
}
