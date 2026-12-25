// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff_c: frange=4
#include "port/types.h"
#include "math/vec.h"
struct Mote {               // one particle: effect handle, position, the point it is tied to, velocity
    GP(char) fx;
    Vec3f pos, home, vel;
    F32 f28;
    F32 leash;
};
struct List {
    GP(Mote) d; S32 n; S32 cap, grow, clr;
    int Count() const { return n; }
    Mote& operator[](int k) { return d[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    Mote& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Cloud {
    char p0[0x34];
    Vec3f pos;
    char p40[0x5cc - 0x40];
    List list;
    char p5e0[4];
    S32 max;
    char p5e8[4];
    Vec3f last;
    char p5f8[0x604 - 0x5f8];
    S32 empty, draining, filling;

    int Rate(float dt) { float k = dt * 0.66f; return (int)((float)max * k); }
};
extern "C" {
extern S32 lbl_803D5298[];
void fn_801E5BBC(Cloud*, float);
int fn_800B1E70(Cloud*, int);
int fn_800B1A1C(Cloud*, int);
void fn_8023AF58(Cloud*, float);
Vec3f fn_800B1768(Cloud*, Vec3f);
int fn_8029198C(char*, const Vec3f*);
int fn_802918DC(char*, const Vec3f*);
}
static inline void Normalize(Vec3f& r)
{
    float l = r.Ref().Length();
    r *= 1.0f / l;
}
static inline Vec3f Unit(const Vec3f& v)
{
    Vec3f u = v;
    Normalize(u);
    return u;
}
// Update the particle cloud p: spawn/refill by emission rate, drag the survivors along with the owner's
// motion and keep each within its leash.
extern "C" void fn_800B206C(Cloud* p, float dt)
{
    fn_801E5BBC(p, dt);
    if (!lbl_803D5298[0]) return;
    if (p->draining == 1) {
        int n = p->Rate(dt);
        if (n <= 0) n = 1;
        int cnt = p->list.Count();
        if (cnt < n) n = cnt;
        int idx = cnt - 1;
        while (n > 0) {
            fn_800B1E70(p, idx);
            idx--;
            n--;
        }
        if (p->list.Count() == 0) {
            p->empty = 1;
            fn_8023AF58(p, 0.0f);
        }
    } else if (p->filling == 1) {
        int n = p->Rate(dt);
        if (n <= 0) n = 1;
        if (p->list.Count() + n > p->max) n = p->max - p->list.Count();
        for (int i = 0; i < n; i++) fn_800B1A1C(p, p->list.Count());
        if (p->list.Count() == 35) p->filling = 0;
    }
    if (p->empty) return;
    Vec3f pos = p->pos;
    Vec3f d = pos - p->last;
    p->last = pos;
    int count = p->list.Count();
    for (int i = 0; i < count; i++) {
        Mote& e = p->list.At(i);
        e.home = e.home + d;
        Vec3f diff = e.home - e.pos;
        if (diff.Length() > e.leash) {
            e.vel = Unit(diff) * e.leash;
            e.pos = e.pos + e.vel;
        } else {
            e.pos = e.home;
            e.home = fn_800B1768(p, p->last);
        }
        fn_8029198C(e.fx, &e.vel);
        fn_802918DC(e.fx, &e.pos);
    }
}
