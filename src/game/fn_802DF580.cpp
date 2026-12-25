#include "port/types.h"
struct V3 { F32 x, y, z; };
struct S {
    S32 id;
    char name[0x20];
    char target[0x20];
    S32 off, loop;
    F32 f4c, f50;
    char kind[0x20];
    V3 pos;
    F32 f80, f84, f88, f8c;
};
struct D {
    S32 id, name, target, on, loop;
    F32 f14, f18;
    S32 kind;
    V3 pos;
    F32 f2c, f30;
};
extern "C" {
int MaterialLayer__ParseTevMode(void*, void*);
int MaterialLayer__ParseLightingMode(void*, void*);
int MaterialLayer__ParseMapType(void*, void*);
}
extern "C" int fn_802DF580(void* a, S* s, D* d)
{
    d->name = MaterialLayer__ParseTevMode(a, s->name);
    if (d->name < 0) return 0;
    d->id = s->id;
    d->target = MaterialLayer__ParseLightingMode(a, s->target);
    if (s->off) d->on = 0;
    else d->on = 1;
    if (!s->loop) d->loop = 0;
    else d->loop = 1;
    d->f14 = s->f4c;
    d->f18 = s->f50;
    int k = MaterialLayer__ParseMapType(a, s->kind);
    d->kind = k;
    switch (k) {
    case 1:
        d->pos = s->pos;
        break;
    case 3:
    case 4:
    case 5:
        d->f2c = s->f80;
        d->f30 = s->f84;
        break;
    case 6:
        d->f2c = s->f88;
        d->f30 = s->f8c;
        break;
    }
    return 1;
}
