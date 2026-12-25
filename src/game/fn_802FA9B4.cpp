#include "port/types.h"
#include "game/vtab.h"
struct El { char pad[0x28]; VS2(a) virtual float S2(float, float, float); };
struct Ring {
    GP(GP(El)) a; S32 n;
    GP(El)& operator[](int k) { return a[k]; }
    int Count() const { return n; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(El)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Sub { char pad[0xe0]; GP(Ring) l; char pad2[0x138 - 0xe4]; F32 f138; };
struct O { char pad[0x40]; GP(Sub) s; char pad2[0x11c - 0x44]; F32 f11c, f120; char pad3[0x148 - 0x124]; F32 f148; char pad4[0x400 - 0x14c]; S32 f400; };
extern "C" {
float fn_802FFF0C(Sub*, float, float, float);
float fn_802FFDD4(Sub*, float, float, float);
float fn_802FFA9C(Sub*, float, float, float);
float fn_802FC844(O*, float, float);
int fn_80003D10(char*, float, float);
float fn_80306524(O*, float, float);
}
// Water height at (x, y): waves, ripples and the splash grid.
extern "C" float fn_802FA9B4(O* o, float x, float y)
{
    float sum = 0.0f;
    int n = o->s->l->Count();
    for (int i = 0; i < n; i++)
        sum += o->s->l->At(i)->S2(o->f148, x + o->f11c, y + o->f120);
    sum += fn_802FFF0C(o->s, o->f148, x + o->f11c, y + o->f120);
    sum += fn_802FFDD4(o->s, o->f148, x + o->f11c, y + o->f120);
    sum += fn_802FFA9C(o->s, o->f148, x + o->f11c, y + o->f120);
    if (o->f400)
        sum += fn_802FC844(o, x, y);
    float k = (float)fn_80003D10((char*)o + 0x404, x, y) / 255.0f;
    sum = sum * k + o->s->f138;
    sum += fn_80306524(o, x + o->f11c, y + o->f120);
    return sum;
}
