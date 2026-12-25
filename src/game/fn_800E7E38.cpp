// ppcdiff-plain: off the piece list at p+0x2b40 must end; random memory makes it endless
// ppcdiff-run: PPC_POKE=a1+0x2b40=0x92100000,0x92100014=0x92100100,0x92100114=0,0x92100000=0x92200000,0x92100100=0x92200100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x2b40=0x92100000,0x92100014=0,0x92100000=0x92200000
// ppcdiff-run: PPC_POKE=a1+0x2b40=0
// ppcdiff_c: frange=2
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Desc { S32 a, b; };
struct Debris; struct Model;
extern "C" {
extern const F32 lbl_80406F68;       // pi
extern GP(char) lbl_80405778;        // object manager
int fn_801CDE2C(S32*, int);
float fn_801CDFCC(S32*, float, float);       // random in [a, b]
int fn_8028D774(const char*, const Vec3f*, Vec3f*, int, int, float, float, int, float, float, int, int, int, int);
void fn_802760C4(Model*, Desc*);
Debris* fn_800A08A0(void*, Desc*, const Vec3f&, const Mtx33&, const Vec3f&, const Vec3f&, float, int, int, float);
void fn_80253E94(char*, Debris*);
}
// 3x3 matrix built from nine values.
struct M33 : Mtx33 {
    M33() {}
    M33(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
        m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; m[6] = g; m[7] = h; m[8] = i;
    }
};
static inline M33 Mul(const M33& a, const M33& b) {
    M33 r(a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6],
          a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7],
          a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8],
          a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6],
          a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7],
          a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8],
          a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6],
          a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7],
          a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8]);
    return r;
}
struct Random {
    S32 seed;
    Random(int s) { fn_801CDE2C(&seed, s); }
    float Range(float a, float b) { return fn_801CDFCC(&seed, a, b); }
};
struct M4 {
    F32 m[16];
    void GetRot(M33& r) const {
        r.m[0] = m[0]; r.m[1] = m[1]; r.m[2] = m[2];
        r.m[3] = m[4]; r.m[4] = m[5]; r.m[5] = m[6];
        r.m[6] = m[8]; r.m[7] = m[9]; r.m[8] = m[10];
    }
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
};
struct Model { char p0[0x10]; M4 mtx; const M4& Mtx() const { return mtx; } };
// One piece of a breakable prop: its model, the debris object made from it and its offset from the prop.
struct Piece { GP(Model) model; GP(Debris) obj; Vec3f off; GP(Piece) next; };
struct Voice { char pad[0xc]; VS1(a) virtual void Event(const char* name); };
struct Thrown {
    char p0[0xa8];
    GP(Voice) voice;    // 0xa8
    char pac[0x2b40 - 0xac];
    GP(Piece) pieces;   // 0x2b40
};
// Spawn the debris pieces of the thrown object s: one debris object per piece of the list at +0x2b40, placed with
// the matrix rot and thrown with random speeds/spins (ranges lo..hi), `scale` size and `lift` extra height.
extern "C" void fn_800E7E38(Thrown* s, float lo, float hi, float lo2, float hi2, float scale, float lift,
                            Vec3f pos, Vec3f vel, M33 rot, const char* effect, const char*)
{
    Vec3f unused0, unused1;     // never used, but they have stack slots in the original
    PORT_TEMP0(Vec3f, spin);
    Vec3f d, v;
    M33 m;
    PORT_TEMP(Random, rng)(-1);
    fn_8028D774(effect, &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    s->voice->Event("catapult_destroy");
    for (Piece* n = s->pieces; n; n = n->next) {
        float life = rng.Range(lo, hi);
        n->model->mtx.GetRot(m);
        d = n->model->mtx.Pos();
        d = d * rot;
        d *= scale;
        d.y += lift;
        v = d * rng.Range(lo2, hi2);
        spin.x = rng.Range(-lbl_80406F68, lbl_80406F68);
        spin.y = rng.Range(-lbl_80406F68, lbl_80406F68);
        spin.z = rng.Range(-lbl_80406F68, lbl_80406F68);
        PORT_TEMP0(Desc, desc);
        fn_802760C4(n->model, &desc);
        n->obj = fn_800A08A0(::operator new(0x37c), &desc, pos + d, Mul(m, rot), vel + v, spin, 1.0f, 1, 1, life);
        fn_80253E94(lbl_80405778, n->obj);
    }
}
