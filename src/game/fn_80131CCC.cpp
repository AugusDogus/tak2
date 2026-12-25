#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_8035F4B4[]; extern "C" char lbl_8035F4A0[];
extern "C" int AvatarGetScriptVarInt(char*, char*, int);
extern "C" Vec3f fn_8023BA5C(char*, int);
extern "C" float fn_80110A24(char*);
struct P { GP(char) pl; char p4[0x2818]; S32 f281c, f2820, f2824; char p2828[0x28bc-0x2828]; S32 f28bc; char p28c0[0x14]; S32 f28d4; F32 cur, delta; U8 b0, b1; };
static inline float GetY(char* pl, int i) { return fn_8023BA5C(pl, i).Ref().y; }
extern "C" void fn_80131CCC(P* p) {
    p->f281c = !AvatarGetScriptVarInt(p->pl, lbl_8035F4B4, 0);
    p->f2820 = !AvatarGetScriptVarInt(p->pl, lbl_8035F4A0, 0);
    p->f28bc = p->f2824;
    float m = 0.0f;
    if (p->f28d4) {
        m = GetY(p->pl, p->b0);
        float y = GetY(p->pl, p->b1);
        if (y < m) m = y;
        y = fn_80110A24(p->pl);
        if (y < m) m = y;
        if (m < 0.0f) m = 0.0f;
    }
    float old = p->cur;
    p->cur = m;
    p->delta = m - old;
}
