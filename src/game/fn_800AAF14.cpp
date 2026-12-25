// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0x92200000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0,0x92100000=0x92300000,0x92100004=0,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0,0x92100004=0x92310000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0x92200000,0x92100004=0x92310000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0x92200000,0x92100004=0,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0,0x92100004=0x92200000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0x92200000,0x92100004=0x92200000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0x92200000,0x92100004=0x92310000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0,0x92100000=0,0x92100004=0,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0,0x92100004=0x92200000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0,0x92100000=0x92200000,0x92100004=0,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0x92300000,0x92100004=0x92200000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0,0x92100004=0x92200000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0,0x92100000=0,0x92100004=0x92200000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0,0x92100004=0x92200000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0x92310000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0,0x92100004=0,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0,0x92100004=0x92310000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92200000,0x92100004=0x92310000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92200000,0x92100004=0,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0x92200000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0x92310000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0,0x92100004=0x92310000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0,0x92100000=0,0x92100004=0x92200000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0,0x92100004=0,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0x92100000,0x92100000=0x92200000,0x92100004=0,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0,0x92100004=0,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0,0x92100000=0x92200000,0x92100004=0x92200000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0,0x92100004=0x92200000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=0
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0x92310000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92200000,0x92100004=0,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92200000,0x92100004=0x92200000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0x92310000,0x92100008=0,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0,a1+0x540=0,0x92100000=0,0x92100004=0x92200000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0x92200000,0x92100004=0x92310000,0x92100008=0x92200000,0x9210000c=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0x92100000,0x92100000=0x92300000,0x92100004=0x92200000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0x92200000 PPC_POKE=a1+0x540=0x92100000,0x92100010=0,a1+0x538=0x1000,a1+0x540=0,0x92100000=0x92300000,0x92100004=0x92200000,0x92100008=0x92320000,0x9210000c=0 PPC_RET=fn_8022961C=0 PPC_FEWVALS=3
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
    char p200[0x250 - 0x200];
    S32 enabled;
    char p254[0x27c - 0x254];
    Vec3f aim;
};
struct Trigger : Entity, Body {
    char p194[0x4f0 - 0x194];
    F32 delay;
    char p4f4[0x51c - 0x4f4];
    GP(char) path;
    S32 on;
    S32 fired;
    S32 hasShot;
    S32 occupied;
    S32 touched;
    char p534[4];
    U32 flags;
    char p53c[4];
    GP(GP(Obj)) users;                   // up to 16 objects inside, null-terminated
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
extern "C" {
extern Vec3f lbl_803D613C;               // zero vector
void fn_800AB214(Trigger*, Obj*, Vec3f*, int);     // trigger touched
}
// Trigger volume (s) against object o: inside-test (bit 0x1000 of s+0x538: o's position in the shape's local box;
// otherwise an overlap query of the two shapes), then the trigger's list of objects inside (s+0x540, up to 16, zero
// ended): an object that left is removed, a new one is added (and flagged 0x20000 at o+0x10c) and fires
// fn_800AB214; with no list every inside frame fires.
extern "C" void fn_800AAF14(Trigger* s, Obj* o)
{
    int in = 0;
    if (s->flags & 0x1000) {
        in = s->GetShape()->Contains(o->Pos());
    } else {
        Shape* a = s->GetShape();
        Pair3 q(a, o->GetShape());
        Pair3* p = &q;
        in = p->Test();
    }
    if (s->users) {
        if (!in) {
            if (s->users[0] && (s->users[0] == o || s->users[1])) in = s->Remove(o);
        } else {
            in = s->Add(o);
        }
    }
    if (in) {
        fn_800AB214(s, o, &lbl_803D613C, 1);
        s->occupied = 1;
    }
}
