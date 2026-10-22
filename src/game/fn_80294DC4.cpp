#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct E { U32 id; char pad[0x4c - 4]; U32 k4c; Vec3f v50; F32 f5c; char pad2[0x110 - 0x60]; };
extern "C" E* lbl_803D66E4[];
extern "C" float lbl_80383CB0[];
extern "C" int fn_80294DC4(unsigned id, Vec3f* v) {
    E* e = (E*)((char*)lbl_803D66E4[0] + (id >> 16) * 0x110);
    if (e->id == id) {
        e->k4c = 0xfafafafa;
        e->f5c = v->Length();
        e->v50 = *v;
        float l = e->v50.Length();
        e->v50 *= lbl_80383CB0[0] / l;
        return 1;
    }
    return 0;
}
