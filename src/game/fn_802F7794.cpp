#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O { V3 a; V3 b; F32 f18; F32 f1c; V3 c; V3 d; F32 f38; V3 g; char blk[0xc8]; char pad2[0x214 - 0x110]; S32 tail[5]; };
extern "C" {
extern const F32 lbl_8038A578[];
extern const F32 lbl_8038A57C[];
extern const F32 lbl_8038A580[];
extern const F32 lbl_8038A584[];
extern const F32 lbl_8038A588[];
extern const F32 lbl_8038A58C[];
extern const F32 lbl_8038A590[];
extern const F32 lbl_8038A594[];
extern const F32 lbl_8038A598[];
extern const F32 lbl_8038A59C[];
extern const F32 lbl_8038A5A0[];
extern const F32 lbl_8038A5A4[];
extern const F32 lbl_8038A5A8[];
extern const F32 lbl_8038A5AC[];
extern const F32 lbl_8038A5B0[];
extern const F32 lbl_8038A5B4[];
extern const F32 lbl_8038A5B8[];
extern const F32 lbl_8038A5BC[];
extern const F32 lbl_8038A5C0[];
extern const F32 lbl_8038A5C4[];
extern const F32 lbl_8038A5C8[];
extern const F32 lbl_8038A5CC[];
extern const F32 lbl_8038A5D0[];
extern const F32 lbl_8038A5D4[];
extern const F32 lbl_8038A5D8[];
void* memset(void*, int, unsigned int);
void fn_802F7E1C(float, float, O*, int, int, int, V3*, V3*);
}
extern "C" O* fn_802F7794(O* o)
{
    o->a.x = lbl_8038A578[0];
    o->a.y = lbl_8038A57C[0];
    o->a.z = lbl_8038A580[0];
    float f31 = lbl_8038A594[0];
    o->b.x = lbl_8038A584[0];
    o->b.y = lbl_8038A588[0];
    o->b.z = lbl_8038A58C[0];
    o->f18 = lbl_8038A590[0];
    o->f1c = f31;
    o->c.x = o->a.x;
    o->c.y = o->a.y;
    o->c.z = o->a.z;
    float k = lbl_8038A598[0];
    o->d.x = k;
    o->d.y = k;
    o->d.z = k;
    o->f38 = lbl_8038A59C[0];
    float m = lbl_8038A5A0[0];
    o->g.x = m;
    o->g.z = m;
    o->g.y = m;
    memset(o->blk, 0, 0xc8);
    V3 v;
    V3 w;
    v.x = lbl_8038A5A4[0];
    v.y = lbl_8038A5A8[0];
    v.z = lbl_8038A5AC[0];
    w.x = lbl_8038A5B0[0];
    w.y = lbl_8038A5B4[0];
    w.z = lbl_8038A5B8[0];
    fn_802F7E1C(f31, f31, o, 0, 1, 1, &v, &w);
    v.x = lbl_8038A5BC[0];
    v.y = lbl_8038A5C0[0];
    v.z = lbl_8038A5C4[0];
    w.x = lbl_8038A5C8[0];
    w.y = lbl_8038A5CC[0];
    w.z = lbl_8038A5D0[0];
    fn_802F7E1C(lbl_8038A5D4[0], lbl_8038A5D8[0], o, 1, 1, 1, &v, &w);
    for (int i = 0; i < 5; i++)
        o->tail[i] = 0;
    return o;
}
