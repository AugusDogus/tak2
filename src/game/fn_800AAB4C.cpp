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
struct Obj;
struct Model { char p0[0x5c]; F32 radius; };
struct Root {
    U32 id;
    char p4[0x30 - 4];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g) virtual int Dead();   // vptr +0x30, slot 54
};
struct Entity : Root {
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
    Vec3f Aim() const { return aim; }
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
struct TypeId { U32 value, mask; };
struct Node { GP(Obj) obj; char p4[0x10]; GP(Node) next; };
struct World {
    char p0[0x2c];
    GP(Node) active;                     // +0x2c
    Node* Next(Node* n) { if (n) return n->next; return active; }
};
extern "C" {
extern GP(World) gActorMgr;           // object manager
extern TypeId kClass_Simple[];
extern Vec3f lbl_803D613C;               // zero vector
int fn_800AA484(Trigger*);               // wanted target kind (-1 = any)
void fn_800AB214(Trigger*, Obj*, Vec3f*, int);     // trigger touched
}
static inline int IsA(Obj* o, const TypeId* t) { return (o->id & t->mask) == t->value; }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
// Trigger volume (p) scan: every live object of type kClass_Simple (of the wanted kind) whose sphere touches ours is
// tested against the oriented box of p's volume (p+0x190) at its point o+0x27c. With a member list (p+0x540, up to
// 16 pointers, null terminated) only entering objects count (and are flagged 0x20000 at +0x10c); leavers are removed.
// Each counted object fires fn_800AB214 when `hit` (p+0x52c = 1); with `once` the scan stops (p+0x530 = 1).
extern "C" void fn_800AAB4C(Trigger* s, int hit, int once)
{
    if (!s->on) return;
    int want = fn_800AA484(s);
    Node* n = gActorMgr->active;
    while (n) {
        Obj* o = n->obj;
        n = gActorMgr->Next(n);
        if (!IsA(o, kClass_Simple)) continue;
        if (o->Dead()) continue;
        if (!o->enabled) continue;
        if (want != -1 && o->kind != want) continue;
        {
            float r = s->model->radius + o->model->radius;
            Vec3f d = s->Pos() - o->Pos();
            if (LenSq(d) > r * r) continue;
        }
        Shape* b = s->GetShape();
        int in = b->Contains(o->Aim());
        if (s->users) {
            if (!in) {
                if (s->users[0] && (s->users[0] == o || s->users[1])) in = s->Remove(o);
            } else {
                in = s->Add(o);
            }
        }
        if (in) {
            if (hit) {
                fn_800AB214(s, o, &lbl_803D613C, 0);
                s->occupied = 1;
            }
            if (once) {
                s->touched = 1;
                return;
            }
        }
    }
}
