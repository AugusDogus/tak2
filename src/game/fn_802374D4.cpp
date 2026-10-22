#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Ent { char pad[8]; V3 pos; S32 i0; S32 i1; unsigned char b0, b1, b2, tab; char pad2[0x4c - 0x20]; };
struct Lst { char pad[0x18]; S32 n; char pad2[4]; GP(GP(Ent)) ents; };
struct Obj { char pad[0xc]; GP(Lst) l; };
extern "C" {
extern F32 lbl_8037FB68[];
extern F32 lbl_8037FB6C[];
extern GP(V3) lbl_803A81F4[];
void fn_801BE0E0(V3*, V3*, int, float);
}
extern "C" void fn_802374D4(Obj* o, int a)
{
    Lst* l = o->l;
    if (l && l->n > 0) {
        float h = lbl_8037FB68[0];
        int n = l->n;
        V3 c;
        V3 e;
        int off = 0;
        do {
            Ent* t = *(GP(Ent)*)(*(GP(char)*)((char*)o->l + 0x20) + off);
            off += 0x4c;
            V3* v = lbl_803A81F4[t->tab];
            V3 s;
            s.x = v[t->i0].x + v[t->i1].x;
            s.y = v[t->i0].y + v[t->i1].y;
            s.z = v[t->i0].z + v[t->i1].z;
            int k = t->b0 | (t->b1 << 8) | (t->b2 << 16);
            V3* w = lbl_803A81F4[t->tab] + k;
            V3 u;
            u.x = s.x + w->x;
            u.y = s.y + w->y;
            u.z = s.z + w->z;
            c.x = u.x * h;
            c.y = u.y * h;
            c.z = u.z * h;
            e = t->pos;
            fn_801BE0E0(&c, &e, a, lbl_8037FB6C[0]);
        } while (--n);
    }
}
