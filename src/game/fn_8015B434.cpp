#include "port/types.h"
#include "math/vec.h"
// Collision query on the stack: vertical line, cast against the collision world.
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
// Header of a block of the stack-like pool.
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
};
struct Pool {
    GP(char) base;
    S32 f4;
    S32 size;
    S32 top;
    S32 last;
    S32 limit;
    char pad[0x30 - 0x18];
    GP(Mark) marks;
    void* Alloc(unsigned n)
    {
        if ((unsigned)(top + n) >= (unsigned)limit) return 0;
        Chunk* p = (Chunk*)(base + top);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return p;
    }
    void Free(Chunk* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                Chunk* p = (Chunk*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((Chunk*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((Chunk*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind();
};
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
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
extern "C" {
extern char lbl_80344E50[], lbl_80344E68[], CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[];
}
struct Result : Chunk {
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { hits = 0; vt = lbl_80344E50; pool = p; }
    Result() { pool = 0; hits = 0; vt = lbl_80344E50; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result; }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free(n);
    } else
        Dtor(n, 3);
}
// Set of layer bits.
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) { v = o.v; }
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct EntityId { S32 w[4]; };
struct World;
struct Entity;
struct Ray;
struct Part;
extern "C" {
extern EntityId kClass_68000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000, kLayer10000000;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8;
extern const U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
extern GP(World) gCollision;
void CCollisionMgr_Cast(World*, Result*, Pool*, Entity*);
void CQuery__dtor(void*, int);
}
struct ShapeList { char pad[0x18]; S32 count; S32 f1c; GP(S32) ids; };
struct Entity {
    EntityId id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    S32 f28;
    GP(Ray) f2c;
    GP(char) vt;
    Entity(const EntityId& i)
    {
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone;
        f14 = kLayerAll;
        f18 = kLayerNone;
        f1c = kLayerNone;
        f20 = kLayerNone;
        f24 = 1;
        f28 = 0;
        f2c = 0;
    }
};
struct Filter {
    GP(char) vt;
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void Set(Ray* r) { ray = r; }
};
struct QueryVt : Entity {
    QueryVt(const EntityId& i) : Entity(i) { vt = CQuery__vtable; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(const EntityId& i) : QueryVt(i)
    {
        f10 |= kLayer20000000;
        list = 0;
        owned = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    void Update()
    {
        if (!list) {
            f24 = 0;
            f28 = 0;
        } else {
            int n = list->count;
            if (n > 1) {
                f24 = 1;
            } else {
                f24 = 0;
                if (n == 1) f28 = list->ids[0];
                else f28 = 0;
            }
        }
    }
};
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Bits {
    U32 v;
    Bits() {}
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 kind;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Part) prim;
    S32 f30;
    Vec3f hit;
    Ray() {
        kind = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
        f30 = 0;
    }
    void Init(U32 c, float a, float b) {
        t1 = b;
        flags.v = (flags.v & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
        flags.v = (flags.v & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        flags.v = (flags.v & ~lbl_80406FD8) | (c & lbl_80406FD8);
        t0 = a;
    }
    int IsSolid() const
    {
        U32 k = flags.v & lbl_80406FD8;
        return k == lbl_80406FC4 || k == lbl_80406FC8;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct QueryXZVt : Query {
    QueryXZVt(const EntityId& i) : Query(i) { vt = lbl_80384B20; }
};
struct QueryXZ : QueryXZVt {
    Ray ray;
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    QueryXZ(const EntityId& i = kClass_68000000) : QueryXZVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.Set(&ray);
        Update();
        ray.Init(lbl_80406FC4, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
};
struct World {
    S32 f0;
    Pool pool;
    Result* Find(Entity* q)
    {
        Pool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        CCollisionMgr_Cast(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
static inline Result* Cast(Entity* q) { gCollision->pool.Rewind(); return gCollision->Find(q); }

struct Clip { char pad[8]; S16 w8; S16 id; };
struct Model {
    U8 b0;
    U8 b1;
    char pad2[0xf0 - 2];
    GP(Clip) clip;                       // +0xf0
    char padf4[0x104 - 0xf4];
    U32 flags;                           // +0x104
    U16 light;                           // +0x108
};
struct Object {
    char pad[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    Vec3f vel;                           // +0x64
    char pad70[0x80 - 0x70];
    GP(Model) model;                     // +0x80
    char pad84[0x194 - 0x84];
    char link[4];                        // +0x194
    Vec3f Row(int i) const { return Vec3f(rot.m[i * 3], rot.m[i * 3 + 1], rot.m[i * 3 + 2]); }
};
struct Speed { S32 f0; F32 v; F32 f8, fc, f10; };
struct Motion {
    char pad[8];
    Speed run;                           // +0x8
    Speed carry;                         // +0x1c
    GP(Speed) cur;                       // +0x30
    void Restore() { carry.v = run.v; }
};
extern "C" float fn_80182684(char*, int);
struct Player : Object {
    char pad198[0x22c - 0x198];
    Motion motion;                       // +0x22c
    char pad260[0x2ec - 0x260];
    F32 full;                            // +0x2ec
    char pad2f0[0x36c - 0x2f0];
    F32 yaw;                             // +0x36c
    char pad370[0x5bf8 - 0x370];
    GP(char) meters;                     // +0x5bf8
    bool Full() const { float need = full; return fn_80182684(meters, 0x14) >= need; }
};
struct Moves { char pad[8]; };
struct Control {
    char pad[0x128];
    Moves moves;                         // +0x128
    char pad130[0x27e4 - 0x130];
    S32 w27e4;
    char pad27e8[0x27f4 - 0x27e8];
    S32 w27f4;
    F32 stick;                           // +0x27f8
    char pad27fc[0x2824 - 0x27fc];
    S32 grounded;                        // +0x2824
    S32 w2828;
    S32 surface;                         // +0x282c
};
struct Carry {
    GP(Player) owner;
    char pad4[0xf0 - 4];
    GP(Control) ctl;                     // +0xf0
    char padf4[0x120 - 0xf4];
    GP(Object) held;                     // +0x120
    S32 charging;                        // +0x124
    S32 w128, w12c;
    S32 slowed;                          // +0x130
    char pad134[0x4d0 - 0x134];
    F32 charge;                          // +0x4d0
};
struct Hud { char pad[0x516c]; char bar[4]; };
extern "C" {
extern GP(Hud) gGame;             // HUD / session
extern struct { F32 dt; F32 w[3]; } lbl_803D5278;   // frame time
extern char gEvents[];              // message hub
void fn_80205680(Object*, float);
void CGameMgr_ShowHint(char*, int, float, int);
int fn_8011A730(char*);
float fn_80182684(char*, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);   // start player animation
int CActor_StartAnimation(Object*, int, int, int, int);        // play animation
void fn_802523D0(Object*);
int fn_80140F58(Moves*, int);
void fn_8013C960(Control*, int, float);
void CEventDispatcher_Send(void*, int, int, Player*, char*);
void fn_8015C52C(Carry*, int);
void fn_80130734(Control*);
void fn_80131CCC(Control*);
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
// Carry-and-throw power (player animations 0x6200..0x6601), per frame. The carried object (s+0x120) rides on the
// player; the charge meter (s+0x4d0) moves between 0 and 3; 0x6200/0x6400 go to the walk cycle 0x6300 when the stick
// is used, 0x6300 back to idle 0x6400; 0x6600 releases the object 0.6 ahead of the player (with a ground probe below
// it), 0x6601 ends the power.
extern "C" void fn_8015B434(Carry* s)
{
    if (s->held) {
        if ((s->held->model->flags & 1) == 0) s->held->model->light = s->owner->model->light;
        s->held->pos = s->owner->pos;
        fn_80205680(s->held, s->owner->yaw);
    }
    if (s->slowed == 0 && s->owner->model->clip->id != 0x6500) {
        s->owner->motion.carry.v = 1.1f;
        s->owner->motion.cur = &s->owner->motion.carry;
        CGameMgr_ShowHint(gGame->bar, 7, 3.0f, 0);
        s->slowed = 1;
    }
    if (s->charging) {
        float rate = -0.25f;
        if (fn_8011A730(s->owner->meters) && s->owner->Full()) rate = 0.25f;
        s->charge += rate * lbl_803D5278.dt;
        s->charge = Max(s->charge, 0.0f);
        s->charge = Min(s->charge, 3.0f);
    }
    switch (s->owner->model->clip->id) {
    case 0x6200:
        s->ctl->w27f4 = 5;
        s->ctl->w27e4 = 4;
        if (s->ctl->stick != 0.0f && s->ctl->grounded) {
            CAvatar_StartAnimation(s->owner, 0x6300, 0, 0, 0, 1);
            CActor_StartAnimation(s->held, 0x100, 0, 0, 0);
        }
        break;
    case 0x6300: {
        float most = 2.0f;
        if (fn_8011A730(s->owner->meters) && s->owner->Full()) most = 3.0f;
        if (s->ctl->stick > most) s->ctl->stick = most;
        if (s->ctl->stick == 0.0f) {
            ZeroVec(s->owner->vel);
            CAvatar_StartAnimation(s->owner, 0x6400, 0, 0, 0, 1);
            CActor_StartAnimation(s->held, 0x200, 0, 0, 0);
        }
        break;
    }
    case 0x6400:
        if (s->ctl->stick != 0.0f && s->ctl->grounded) {
            CAvatar_StartAnimation(s->owner, 0x6300, 0, 0, 0, 1);
            CActor_StartAnimation(s->held, 0x100, 0, 0, 0);
        }
        break;
    case 0x6500:
        s->ctl->w27f4 = 4;
        s->ctl->w27e4 = 5;
        break;
    case 0x6600: {
        int force = 1;
        s->ctl->w27f4 = 4;
        s->ctl->w27e4 = 5;
        if (s->held && (s->held->model->flags & 1)) {
            Vec3f fwd = s->owner->Row(2);
            Vec3f p = s->owner->pos + fwd * 0.6f;
            s->held->pos = p;
            ZeroVec(s->held->vel);
            fn_802523D0(s->held);
            s->held->model->b1 &= 0x7f;
            PORT_TEMP0(QueryXZ, q);
            q.f14 = kLayerC0000000;
            q.Above(s->held->pos, 0.25f);
            if (Cast(&q)) {
                if (s->held->pos.y - 0.1f < q.ray.hit.y) {
                    int snd = fn_80140F58(&s->ctl->moves, s->ctl->surface);
                    fn_8013C960(s->ctl, snd, 0.5f);
                }
            }
            CEventDispatcher_Send(gEvents, 0x200df, 0, s->owner, s->held ? s->held->link : 0);
            if (s->charging) fn_8015C52C(s, force);
            s->owner->motion.Restore();
            s->owner->motion.cur = &s->owner->motion.run;
            s->held = 0;
            CQuery__dtor(&q, 2);
        }
        break;
    }
    case 0x6601:
        fn_80130734(s->ctl);
        break;
    }
    fn_80131CCC(s->ctl);
}
