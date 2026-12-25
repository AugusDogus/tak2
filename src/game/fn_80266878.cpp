#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Extent {
    Vec3f lo, hi;
    Extent(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
};
struct Query {
    S32 kind; Vec3f lo; Vec3f hi; F32 radius; GP(M33) rot; GP(Vec3f) pos;
    void SetBox(const Extent& e) { lo = e.lo; hi = e.hi; radius = hi.Ref().Length(); }
};
struct Placed : Query {
    M33 r;
    Vec3f p;
    Placed() { kind = 2; rot = &r; pos = &p; }
    void SetPos(const Vec3f& v) { p = v; }
};
struct Def { S32 flags; Vec3f ext; Vec3f at; M33 rot; char name[0x20]; F32 gain; char pad[0x98 - 0x64]; F32 f98; };
struct Params { char d[0x38]; };
struct Rect { F32 x0, y0, x1, y1; };
extern "C" {
void* __builtin_new(unsigned);
extern S32 lbl_80405750;
Rect* fn_8021D270(Rect*, int);
char* fn_802C44FC(void*, Rect*, float, int);
int fn_8025F9D4(const char*);
void* fn_802654D0(Params*, Def*);
char* fn_802656C0(void*, int, Query*, int, float, Params*, float);
void fn_802C4864(void*, void*);
}
struct O { char pad[0xb0]; GP(char) grid; S32 cnt; };
inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Creates the area described by d and enters it in the grid (made on first use); 0 when that fails.
extern "C" char* fn_80266878(O* o, Def* d)
{
    if (o->grid == 0) {
        void* mem = __builtin_new(0x40);
        Rect t;
        fn_8021D270(&t, lbl_80405750);
        o->grid = fn_802C44FC(mem, &t, 8.0f, 0x20);
        if (o->grid == 0) return 0;
    }
    Params p;
    int kind = fn_8025F9D4(d->name);
    float gain = d->gain;
    fn_802654D0(&p, d);
    Placed q;
    q.SetBox(Extent(Neg(d->ext), d->ext));
    Vec3f v1, v2, v3, v4, v5;   // not used
    q.r = d->rot;
    q.SetPos(d->at);
    char* a = fn_802656C0(__builtin_new(0xb0), o->cnt++, &q, kind, gain, &p, d->f98);
    if (!a) return 0;
    fn_802C4864(o->grid, a);
    return a;
}
