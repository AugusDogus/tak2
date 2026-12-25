// ppcdiff-run: --sane PPC_POKE=a1+0x870=0 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x870=0 PPC_RET=fn_802ABAD4=2
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1
// ppcdiff-run: --sane PPC_POKE=a1+0x870=0 PPC_RET=fn_802ABAD4=0 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1 PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
struct Creature {
    char p0[0x34];
    Vec3f pos;            // 0x34
    Mtx33 rot;            // 0x40
    char p64[0x80 - 0x64];
    GP(char) model;       // 0x80
    char p84[0x574 - 0x84];
    GP(GP(char)) skin;    // 0x574
    char p578[0x7fc - 0x578];
    Vec3f grab;           // 0x7fc
    F32 box[0x1a];        // 0x808
    S32 grabSet;          // 0x870
    char p874[0x88c - 0x874];
    S32 size;             // 0x88c
};
extern "C" {
int fn_8020F088(void*, Vec3f*, F32*, F32*, F32*, F32*, F32*, F32*, F32*);
int fn_802ABAD4(char*, int, const char*);      // model int property
}
extern "C" char lbl_8035D488[];
// World position of a creature's grab point (out). The local point (+0x7fc) is set up once (+0x870): from the
// model's bounds (fn_8020F088, box into +0x808) shifted by (0, -0.25, 0.85), or by (0, -0.35, 0.9) when the
// model's size property (+0x88c) is non-zero. It is then taken through the creature's matrix (+0x40) and position.
extern "C" void fn_800DEC10(Creature* s, Vec3f* out)
{
    if (s->grabSet == 0) {
        F32 a, b, c, d, e, f;
        fn_8020F088(PORT_F(GP(void), s->skin[0], 0xd8), (Vec3f*)s->box, &s->grab.x, &a, &b, &c, &d, &e, &f);
        s->size = fn_802ABAD4(s->model, 3, lbl_8035D488);
        if (s->size == 0) s->grab += Vec3f(0.0f, -0.25f, 0.85f);
        else s->grab += Vec3f(0.0f, -0.35f, 0.9f);
        s->grabSet = 1;
    }
    Vec3f r = s->grab * s->rot + s->pos;
    *out = r;
}
