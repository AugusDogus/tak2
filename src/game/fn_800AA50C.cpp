// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff: vfill=3 vargs=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x1000,0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x1000,0x92800024=0x92810000,0x92810000=0,0x92810004=0,0x92810008=0,0x92800020=0x92820000,0x92820000=0x3f800000,0x92820004=0,0x92820008=0,0x9282000c=0,0x92820010=0x3f800000,0x92820014=0,0x92820018=0,0x9282001c=0,0x92820020=0x3f800000,0x92800004=0,0x92800008=0,0x9280000c=0,0x92800010=0x40a00000,0x92800014=0x40a00000,0x92800018=0x40a00000 PPC_VRET=0x92800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0 PPC_VRET=0x92800000 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0,0x92700000=0x92601000,0x92700004=0x92600000,0x92700008=0 PPC_VRET=0x92800000 PPC_RET=fn_8022961C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a1=0x92500000,a2=1,a3=0 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0,0x92700000=0 PPC_VRET=0x92800000 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x2000,0x925003cc=0x92830000,0x926003cc=0x92830000,0x926013cc=0x92830000,0x9250051c=0x92840000,0x92840018=2,0x9284001c=0x92850000,0x92850000=0,0x92850004=0,0x92850008=0x40000000,0x9285000c=0x40400000,0x92850010=0,0x92850014=0 PPC_VRET=1 PPC_RETF=fn_8026CE3C=0.5 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=1,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410010=2,0x924003e4=2,0x924003dc=0x92600000,0x924003e0=0x92601000,0x92600034=0x3f800000,0x92600038=0,0x9260003c=0,0x92601034=0x41200000,0x92601038=0,0x9260103c=0,0x92500540=0x92700000,0x92700000=0x92600000,0x92700004=0,0x92700008=0,0x92500538=0x2000,0x9250051c=0x92840000,0x92840018=0 PPC_VRET=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500520=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Collision shape of an object (box shape): Contains as in fn_80230130.
struct Box {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    bool Contains(const Vec3f& p) const
    {
        return !(p.x < Lo().x) && !(p.x > Hi().x) && !(p.y < Lo().y) && !(p.y > Hi().y) && !(p.z < Lo().z) && p.z <= Hi().z;
    }
};
static inline Vec3f MulCol(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Shape {
    S32 kind;
    Box box;                 // +4
    F32 radius;
    GP(Mtx33) rot;           // +0x20
    GP(Vec3f) pos;           // +0x24
    // Is a world point inside the oriented box?
    bool Contains(const Vec3f& w) const { Vec3f p = MulCol(w - *pos, *rot); return box.Contains(p); }
};
struct Body { VS8(a) VS6(b) virtual Shape* GetShape(); };   // slot 14
// Overlap query of two oriented boxes on the stack (kind 3, vtable lbl_803736A8, test fn_8022961C).
// Proved by fn_800AC8D4: three constructor levels, kind before the vtable, call through a pointer.
struct Pair;
extern "C" {
extern char lbl_803736A8[];              // vtable of the box pair query
extern char lbl_80344EA0[];              // vtable of pooled objects
int fn_8022961C(Pair*);                  // box against box
}
struct Pooled {
    GP(void) pool;
    S32 link[3];
    GP(char) vt;
    Pooled(void* p) { pool = p; }
    ~Pooled() { vt = lbl_80344EA0; }
};
struct Pair : Pooled {
    S32 kind;
    GP(Shape) a;
    GP(Shape) b;
    Pair(void* p, int k, Shape* x, Shape* y) : Pooled(p) { kind = k; vt = lbl_803736A8; a = x; b = y; }
};
struct Pair3 : Pair {
    U32 flags;
    S32 hit;
    Vec3f pts[48];
    char pad268[0x3e0 - 0x268];
    Pair3(Shape* x, Shape* y) : Pair(0, 3, x, y) { flags = 0; }
    int Test() { return fn_8022961C(this); }
};
struct Obj;
struct Carrier { S32 f0; VS1(ca) virtual void Get(GP(void)* out); };       // vptr +4
struct Curve {
    char p0[0x14];
    VS1(sp) virtual Vec3f At(float t);   // vptr +0x14
};
struct Spline : Curve {
    S32 n;                               // +0x18
    GP(Vec3f) pts;
};
struct Model { char p0[0x5c]; F32 radius; };
struct Entity {
    U32 id;
    char p4[0x34 - 4];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Model) model;
    char p84[0x10c - 0x84];
    U32 flags10c;
    char p110[0x190 - 0x110];
    const Vec3f& Pos() const { return pos; }
};
struct Obj : Entity, Body {
    char p194[0x1fc - 0x194];
    S32 kind;
    char p200[0x3cc - 0x200];
    GP(Carrier) carrier;
};
struct Trigger : Entity, Body {
    char p194[0x4f0 - 0x194];
    F32 delay;
    char p4f4[0x51c - 0x4f4];
    GP(Spline) path;
    S32 on;
    S32 fired;
    S32 hasShot;
    S32 occupied;
    S32 touched;
    char p534[4];
    U32 flags;
    char p53c[4];
    GP(GP(Obj)) users;                   // up to 16 objects inside, null-terminated
    int Has(U32 f) const { return (flags & f) == f; }
    void SetOccupied(int v) { occupied = v; }
    void SetTouched(int v) { touched = v; }
    // Take an object off the list.
    int Remove(Obj* o)
    {
        for (int i = 0; users[i]; i++) {
            if (users[i] == o) {
                do {
                    users[i] = users[i + 1];
                    i++;
                } while (users[i]);
                return 0;
            }
        }
        return 0;
    }
    // Put an object on the list; 0 when it is already there.
    int Add(Obj* o)
    {
        int n;
        for (n = 0; users[n]; n++)
            if (users[n] == o) return 0;
        if (n < 16) {
            users[n] = o;
            o->flags10c |= 0x20000;
        }
        return 1;
    }
};
// Cross product with cofactors, proved by fn_801B1D18, fn_801B5CF8, fn_801B05A4, fn_801B299C. Needs port/types.h, math/vec.h.
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
struct Level { char p0[0x10]; S32 players; };
struct Globals {
    char p0[0x3a0];
    GP(Level) level;
    char p3a4[0x3dc - 0x3a4];
    GP(Obj) players[2];
    U32 count;
    int Num() const { return level->players; }
    Obj* Get(unsigned i) { return i < count ? players[i] : 0; }
};
extern "C" {
extern GP(Globals) lbl_80404F64;
extern Vec3f lbl_803D613C;               // zero vector
float fn_8026CE3C(Spline*, int);         // parameter of a point
void fn_800AB214(Trigger*, Obj*, Vec3f*, int);     // trigger touched
}
static inline int IsNull(const void* v) { return v == 0; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline int Behind(const Vec3f& a, const Vec3f& b) { return Y(Cross(a, b)) <= 0.0f; }
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
// Trigger zone update: for each player (t+0x538 flags 0x2000: behind the path polyline, 0x1000: inside the
// oriented box of the sub-object, else: shape query) keeps the list of players inside (t+0x540, 16 entries).
extern "C" void fn_800AA50C(Trigger* s, int hit, int once)
{
    if (!s->on) return;
    for (int i = 0; i < lbl_80404F64->Num(); i++) {
        Obj* o = lbl_80404F64->Get(i);
        if (IsNull(o)) break;
        int in = 0;
        if (s->Has(0x2000)) {
            GP(void) out;
            o->carrier->Get(&out);
            if (IsNull(out)) {
                in = 0;
            } else {
                Vec3f a, b;
                Vec3f c = o->Pos();
                int n = s->path->n;
                if (n > 0) {
                    float best;
                    int idx;
                    for (int j = 0; j < n; j++) {
                        Vec3f p, q;
                        p = s->path->pts[j];
                        if (j > 0) {
                            q = s->path->pts[j - 1];
                            SetY(q, 0.1f);
                            SetY(p, 0.1f);
                        }
                        p = p - c;
                        if (j == 0) {
                            idx = 0;
                            best = LenSqXZ(p);
                        } else {
                            float d = LenSqXZ(p);
                            if (!(d >= best)) {
                                best = d;
                                idx = j;
                            }
                        }
                    }
                    best = fn_8026CE3C(s->path, idx) + 0.1f;
                    a = s->path->pts[idx];
                    b = s->path->At(best);
                    SetY(a, 0.1f);
                    SetY(b, 0.1f);
                    SetY(c, 0.1f);
                    Vec3f u = a - c, v = b - c;
                    in = Behind(u, v);
                }
            }
        } else if (s->flags & 0x1000) {
            in = s->GetShape()->Contains(o->Pos());
        } else {
            Shape* a = s->GetShape();
            Pair3 q(a, o->GetShape());
            Pair3* p = &q;
            in = p->Test();
        }
        if (!IsNull(s->users)) {
            if (!in) {
                if (s->users[0] && (s->users[0] == o || s->users[1])) in = s->Remove(o);
            } else {
                in = s->Add(o);
            }
        }
        if (in) {
            if (hit) {
                fn_800AB214(s, o, &lbl_803D613C, 0);
                s->SetOccupied(1);
            }
            if (once) {
                s->SetTouched(1);
                return;
            }
        }
    }
}
