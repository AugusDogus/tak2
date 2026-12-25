#include "port/types.h"
#include "math/vec.h"
struct Creature;
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; char pad220[0x32c - 0x220]; S32 m32c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;                  // +0x40, +0x64
    char pad70[0x10]; GP(Model) model;     // +0x80
    char pad84[0x24c - 0x84]; S32 m24c, m250;
    char pad254[0x534 - 0x254]; F32 m534;
    char pad538[0x77c - 0x538]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868, m86c, m870;
    char pad874[0x898 - 0x874]; S32 m898; char pad89c[0x8dc - 0x89c]; GP(void) effect;   // +0x8dc
    char pad8e0[0x908 - 0x8e0]; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    F32 volume; GP(Creature) partner; F32 stateTime;     // +0x948
    Vec3f effectPos; S32 running; F32 since, until;      // +0x954
    char pad96c[4]; S32 armed; char pad974[4];           // +0x970
    Vec3f grab; F32 goalYaw, goalTurn, goalDistSq;       // +0x978
    GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[4]; GP(void) group; char pada80[4]; Vec3f home, startPos;   // +0xa7c, +0xa84, +0xa90
    char pada9c[0xac4 - 0xa9c]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    const Vec3f& Goal() const { return goal; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D5278[], lbl_803D527C[], lbl_803D5280[];   // frame time, game times
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void CEnemy_SetState(Creature*, int);                       // set state
}
// Collision query classes: StageEntity <- Query <- SegQuery (a segment). Vtable pointers are plain members here.
struct Chunk;
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top;
    S32 last;
    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    Mark() { Clear(); }
};
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; } };
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405BD8;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24, f28;
    GP(void) f2c;
    GP(char) vt;
    void SetPrim(int p, int all) { f24 = all; f28 = p; }
    StageEntity(const Id16& i) {
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone;
        f14 = kLayerAll;
        f18 = kLayerNone;
        f1c = kLayerNone;
        f20 = kLayerNone;
        SetPrim(0, 1);
        f2c = 0;
    }
};
struct Filter {
    GP(char) vt;
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void SetRay(Ray* r) { ray = r; }
};
struct Targets { char p0[0x18]; S32 count; S32 f1c; GP(S32) ids; };
struct Query;
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = CQuery__vtable; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= kLayer20000000;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    void SetTargets() {
        if (targets == 0) {
            f24 = 0;
            f28 = 0;
            return;
        }
        int n = targets->count;
        if (n > 1) {
            f24 = 1;
        } else {
            f24 = 0;
            if (n == 1) f28 = targets->ids[0];
            else f28 = 0;
        }
    }
};
struct Bits {
    U32 v;
    void Set(U32 x, U32 mask)
    {
        v &= ~mask;                      // two statements: the instruction count matters in loops
        v |= x & mask;
    }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Prim) prim;
    S32 f30;
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        Bits f; f.v = 0;
        f.Set(lbl_80406FBC, lbl_80406FD4);
        f.Set(lbl_80406FAC, lbl_80406FD0);
        f.Set(lbl_80406FC0, lbl_80406FD8);
        t0 = 0.0f;
        t1 = 1.0f;
        flags = f;
        f30 = 0;
    }
    Ray& Self() { return *this; }        // keeps a copy of the address for the hit test
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& a, const Vec3f& b) { Start() = a; Dir() = b - a; }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    void Destroy(int) asm("CastQuery_dtor_a");
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
};
struct HitRec {
    GP(void) obj;
    GP(void) sub;
    Vec3f pos, nrm;
    U16 mat;
    U8 surf;
    F32 t;
    GP(Prim) prim;
    GP(void) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
    HitRec() { sub = 0; }
};
struct Segment { Vec3f a, b; };
extern "C" {
void CEnemy_TurnToward(Creature*, Vec3f*);        // face a point
int fn_800D5BC8(Creature*, float);
int fn_800D829C(void*, Creature*, int);
int fn_800DA1A0(void*, Creature*, Vec3f*);
void CMover_MoveForward(Creature*, float);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Enemy "guard post" behaviour: stay near the post (o+0x90c). The aim point is 5 units past the post as seen from the
// enemy, or, with a ward object (o+0xa7c), 10 units from the post toward the ward's point. More than 5 away from the
// aim point: run back (state 0x10). Otherwise idle / walk, and in action 1 attack when the target is close.
// The original also constructs (and destroys) a segment query here that it never casts.
extern "C" void fn_800BEE90(Creature* p)
{
    PORT_TEMP0(Vec3f, t);
    Segment s;                           // unused, as the query: only their stack space and set-up remain
    SegQuery q;
    HitRec h;
    if (p->running) { q.Destroy(2); return; }
    if (p->m870) {
        if (!(p->dist < 25.0f)) {
            CEnemy_SetState(p, 3);
            q.Destroy(2);
            return;
        } else {
            p->event = 3;
            CEnemy_SetState(p, 0x10);
            q.Destroy(2);
            return;
        }
    }
    if (p->group) {
        if (!fn_800D829C(p->group, p, 0)) {
            CEnemy_SetState(p, 8);
            q.Destroy(2);
            return;
        }
        fn_800DA1A0(p->group, p, &t);
        t = t - p->goal;
        NormFast(t);
        t = t * 10.0f;
        t = t + p->goal;
        SetY(t, p->Pos().y);
    } else {
        t = p->goal - p->Pos();
        t.Normalize();
        t = t * 5.0f;
        t = t + p->goal;
        SetY(t, Y(p->Pos()));
    }
    {
        PORT_TEMP(Vec3f, at)(t);
        CEnemy_TurnToward(p, &at);
    }
    if (!(LenSq(t.Ref() - p->Pos()) <= 25.0f)) {
        p->event = 3;
        CEnemy_SetState(p, 0x10);
        q.Destroy(2);
        return;
    }
    switch (p->phase) {
    case 0:
        if (!(LenSq(p->Pos() - t.Ref()) >= 2.0f)) {
            fn_800B6808(p, 5);
        } else {
            p->aimYaw = p->goalYaw;
            p->aimPitch = 0.0f;
            p->turnOn = 1;
            p->aimOn = 1;
            CActor_StartAnimation(p, 0x300, 0, 0, 0);
            fn_800B6808(p, 1);
        }
        break;
    case 1:
        if (fn_800D5BC8(p, 1.0f) || !(LenSq(p->Pos() - t.Ref()) >= 2.0f)) {
            CActor_StartAnimation(p, 0x400, 1, 0, 0);
            CMover_MoveForward(p, 0.0f);
            fn_800B6808(p, 5);
            p->running = 1;
            p->since = lbl_803D527C[0];
        } else if (!(p->dist >= 4.0f)) {
            CEnemy_SetState(p, 9);
        } else {
            p->aimPitch = 0.0f;
            p->aimYaw = p->goalYaw;
            p->speed = 4.5f;
            p->turnOn = 1;
            p->aimOn = 1;
            p->moveOn = 1;
        }
        break;
    case 5:
        CEnemy_SetState(p, 3);
        break;
    }
    q.Destroy(2);
}
