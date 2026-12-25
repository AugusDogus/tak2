#include "port/types.h"
#include "math/vec.h"
struct Rec { Vec3f a; Vec3f b; U8 c0, c1, c2, c3; F32 f; S16 h; S16 s22; };
struct Ent { Vec3f a; Vec3f b; U8 c0, c1, c2, c3; F32 f; S16 h; Ent() {} };
struct Slot { S32 v; };
struct O { char pad[0xc]; S32 f0c; S32 p10; GP(Ent) arr; S32 n; Slot slots[10]; };
extern "C" {
U16* dblFindSection(int, const char*, int, int);
Rec* dblGetItem(U16*, int);
int EffectHandle__SelectTextureSet(int);
void fn_802EE180(Slot*, int, int);
}
extern "C" int fn_802EC5F4(O* o, int key, int last)
{
    U16* t = dblFindSection(0x608, "1000", key, 0);
    if (t) {
        o->n = *t;
        o->arr = new Ent[*t];
        unsigned i;
        for (i = 0; i < *t; i++) {
            Rec* r = dblGetItem(t, i);
            if (r) {
                o->arr[i].a = r->a;
                o->arr[i].b = r->b;
                o->arr[i].h = r->h;
                o->arr[i].f = r->f;
                o->arr[i].c0 = r->c0;
                o->arr[i].c1 = r->c1;
                o->arr[i].c2 = r->c2;
                o->arr[i].c3 = r->c3;
                last = r->s22;
            }
        }
        EffectHandle__SelectTextureSet(o->f0c);
        for (i = 0; i < 10; i++) fn_802EE180(&o->slots[i], last, o->arr[i].h);
    }
    return 1;
}
