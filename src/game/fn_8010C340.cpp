#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    Chunk() {}
    virtual ~Chunk();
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
// Collision query classes: CStageEntity <- CQuery <- CQuerySeg (segment). Vtable pointers are plain members here.
struct Obj;
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; } };
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_68000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405C28;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
extern F32 lbl_80405900, lbl_80405908;
void CQuery__dtor(void*, int);                 // query destructor
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Obj) f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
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
    void SetRay(Ray* r) { ray = r; }
};
struct Targets : Chunk {
    char p14[4];
    S32 count; S32 f1c; GP(GP(Obj)) ids;
};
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
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Prim) prim;
    S32 f30;
    Vec3f hit;
    Ray() {
        type = 1;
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
        U32 f = flags.v;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, c, lbl_80406FD8);
        flags.v = f;
        t1 = b;
        t0 = a;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
static inline void SetBits(U32& f, U32 v, U32 m) { f = (f & ~m) | (v & m); }
struct LineQueryVt : Query {
    LineQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B20; }
};
// Vertical line query.
struct LineQuery : LineQueryVt {
    Ray ray;
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    LineQuery(const Id16& i = kClass_68000000) : LineQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
        SetBits(ray.flags.v, lbl_80406FBC, lbl_80406FD4);
        SetBits(ray.flags.v, lbl_80406FAC, lbl_80406FD0);
        SetBits(ray.flags.v, lbl_80406FC4, lbl_80406FD8);
        ray.t1 = lbl_80405908;
        ray.t0 = 0.0f;
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
    LineQuery* Self() { return this; }
    ~LineQuery() { CQuery__dtor(Self(), 2); }
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result(p); }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}
struct Engine;
extern "C" {
extern GP(Engine) gCollision;
void CCollisionMgr_Cast(Engine*, Result*, Pool*, Query*);
}
struct Engine {
    S32 f0;
    Pool pool;
    Result* Find(Query* q)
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
static inline Result* Cast(Query* q) { gCollision->pool.Rewind(); return gCollision->Find(q); }
struct Player;
struct Listener { S32 f0; VS1(a) virtual void Active(S32* out); };
struct PickupType { char p0[8]; S32 flags; char pc[0x10]; S32 item; char p20[0x3c]; F32 amount; };
struct Pickup {
    char p0[0x34]; Vec3f pos; char p40[0x198]; char name[0x3b4]; F32 f58c; char p590[0x44]; S32 kind; char p5d8[4];
    GP(PickupType) type; char p5e0[0x20]; S32 count; char p604[0x38]; S32 f63c;
    int Has(int f) const { return type->flags & f; }
    int Is(int k) const { return kind == k; }
};
struct Powers {
    char p0[0x108]; F32 f108; char p10c[0xa4]; S32 f1b0; S32 f1b4; S32 mode;
    bool Busy() const { return mode != 0; }
    bool Free() const { return f1b0 == 0 || f1b0 == 5; }
};
struct Fighter;
extern "C" int fn_80146D00(char*, int);
struct Actions {
    S32 f0, f4; char machine[0x278]; S32 kind;
    void Start(int n) { fn_80146D00(machine, n); }
    void SetKind(int k) { kind = k; }
};
struct Player {
    char p0[0x34]; Vec3f pos; char p40[0x1d0]; S32 f210; char p214[0xc]; F32 radius; char p224[0x108];
    S32 state; char p330[0x8c]; GP(Listener) listener; char p3c0[0x78]; GP(Fighter) fighter;
    char p43c[0xa30]; F32 fe6c; char pe70[0x2e4]; Actions act; char p13d8[0x4820]; GP(Powers) powers;
    char p5bfc[0x8d8]; S32 f64d4; GP(Pickup) f64d8; char p64dc[0x20]; Vec3f f64fc; char p6508[0x30]; F32 f6538; F32 f653c; F32 f6540;
    void Hold(Pickup* o) { f64d8 = o; if (o) f64fc = o->pos; }
};
struct LevelInfo { S32 f0, world; };
struct Game { char p0[0x3a0]; GP(LevelInfo) info; };
struct Store { char p0[0x5010]; };
struct Save { char p0[0x15c]; Store store; };
struct WorldDef { char p0[0x20]; S32 flags; char p24[0x10]; };
struct NameAmount { GP(const char) name; S32 f4; F32 amount; };
extern "C" {
extern GP(Game) gWorld;
extern GP(Save) gGame;
extern char gEvents[];                  // message hub
extern WorldDef gLevels[];
extern NameAmount lbl_803A2A38[];
void Pickup__GetHitResponseData(int id, GP(Pickup)* obj, Vec3f* pos, Vec3f* v, GP(S32)* state);
void CEventDispatcher_Send(void*, int, void*, void*, void*);
void fn_801CA8D4(void*, int, void*, void*);
void fn_80115880(Player*, float);
void fn_8011B154(Powers*, int, float);
void fn_801380EC(Fighter*);
void fn_8011B2A8(Powers*, float);
void fn_80115A54(Player*, float);
int ParticleEffect_Spawn(const char* name, Vec3f* pos, int, int, int, float, float, int, float, float, int, int, int, int);
int fn_8011B9B8(Powers*, int, int, float);
void fn_8011AF60(Powers*, int);
void fn_8011AFE4(Powers*, int);
int strcasecmp(const char*, const char*);   // strcmp
int PersistentData__AddValue(Store*, const char*, const char*, int, int);
int fn_8011B8B0(Powers*, int);
int PersistentData__TallyDataByNameImpl(Store*, const char*);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
void fn_8011C600(Powers*);
void fn_8009C0C4(Pickup*, float);
void fn_80118F90(Player*, Pickup*);
int fn_8013D230(Fighter*);
}
static inline int Level() { return gWorld->info->world; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }

// Player touches a pickup / trigger object (id): per-kind and per-level effects (speed, health, mana, juju powers, feathers
// by name table, collectibles), carry start, and a ground snap when riding.
extern "C" void fn_8010C340(Player* self, int id)
{
    int done = 0;
    PORT_TEMP0(Vec3f, pos);
    PORT_TEMP0(Vec3f, vel);
    Vec3f ground;
    PORT_TEMP0(LineQuery, q);
    PORT_TEMP0(GP(Pickup), it);
    PORT_TEMP0(GP(S32), taken);
    Pickup__GetHitResponseData(id, &it, &pos, &vel, &taken);
    if (self->f210 > 2) return;
    if (it->Is(7)) return;
    if (gLevels[Level()].flags & 0x80) {
        if (it->Is(0x11) || it->Is(0x12) || it->Is(3) || it->Is(1) || it->Is(0xd) || it->Is(5) || it->kind == 4
            || it->Is(0x14) || it->Is(0x13) || it->Is(6))
            CEventDispatcher_Send(gEvents, 0xa0006, (void*)it->kind, self, 0);
    }
    if (it->Is(0x11)) {
        *taken = 1;
        if (Level() == 0x20) self->f6540 = 3.0f;
        if (Level() == 0x26) fn_80115880(self, 0.4f);
        if (Level() == 0x27) fn_8011B154(self->powers, 1, 300.0f);
        if (Level() > 0x18 && Level() <= 0x1b) {
            self->fe6c += 0.5f;
            if (!(self->fe6c <= 1.0f)) self->fe6c = 1.0f;
        }
        if (Level() == 0x25) fn_8011B154(self->powers, 1, 2000.0f);
        if (Level() == 0x28) fn_8011B154(self->powers, 1, 300.0f);
        if (Level() == 0x1f) {
            done = 1;
            if (!(__builtin_fabsf(self->f6538 - 2.0f) >= 1e-7f)) {
                self->f6538 = 1.5f;
                fn_801CA8D4(gEvents, 0xa0133, 0, self);
            } else if (!(__builtin_fabsf(self->f6538 - 1.5f) >= 1e-7f)) {
                self->f6538 = 1.0f;
                fn_801CA8D4(gEvents, 0xa0133, 0, self);
            }
        }
    }
    if (it->Is(0x12)) {
        *taken = 1;
        if (Level() == 0x1f && self->state == 11) fn_801380EC(self->fighter);
        if (Level() > 0x18 && Level() <= 0x1b) {
            self->fe6c -= 0.5f;
            if (!(self->fe6c >= 0.0f)) self->fe6c = 0.0f;
        }
        if (Level() == 0x25) fn_8011B2A8(self->powers, self->powers->f108);
        if (Level() == 0x20) self->f6540 = 0.0f;
        if (Level() == 0x26) fn_80115880(self, -0.4f);
        if (Level() == 0x27) fn_8011B2A8(self->powers, 300.0f);
        if (Level() == 0x28) fn_8011B2A8(self->powers, 300.0f);
    }
    if (it->kind == 3) {
        fn_80115A54(self, self->radius * 0.1f);
        ParticleEffect_Spawn("HealthShrineOn", &self->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        *taken = 1;
    }
    if (it->Is(0xf)) {
        done = 1;
        if (!(__builtin_fabsf(self->f6538 - 2.0f) >= 1e-7f)) self->f6538 = 1.5f;
        else if (!(__builtin_fabsf(self->f6538 - 1.5f) >= 1e-7f)) self->f6538 = 1.0f;
        *taken = 1;
    }
    if (it->type->flags & 4) {
        if (it->type->flags & 0x8000) {
            PORT_TEMP0(S32, act);
            self->listener->Active(&act);
            if (!act) return;
        }
        *taken = 1;
        if (it->Is(1) || it->Is(0xd)) {
            fn_8011B9B8(self->powers, 3, 0, 3.0f);
            done = 1;
            fn_8011B154(self->powers, 1, 150.0f);
            fn_80115880(self, 0.05f);
        }
        if (it->Is(0x14) || it->Is(0x13)) {
            fn_8011B9B8(self->powers, 3, 0, 1.0f);
            done = 1;
            fn_8011B154(self->powers, 1, 25.0f);
            fn_80115880(self, 0.005f);
        }
        if (it->Is(4) || it->Is(6)) {
            fn_8011B9B8(self->powers, 3, 0, 1.0f);
            done = 1;
            fn_8011B154(self->powers, 1, 100.0f);
            fn_80115880(self, 0.1f);
        }
        if (it->Is(5)) {
            fn_8011B9B8(self->powers, 3, 0, 10.0f);
            done = 1;
            fn_8011B154(self->powers, 1, 200.0f);
            fn_80115880(self, 0.025f);
        }
        if (it->type->flags & 0x20000) {
            done = 1;
            fn_8011AF60(self->powers, it->count);
        } else if (it->type->flags & 0x40000) {
            done = 1;
            fn_8011AFE4(self->powers, it->count);
        }
        switch (it->kind) {
        case 0x16:
            for (int i = 0; i < 10; i++)
                if (strcasecmp(lbl_803A2A38[i].name, it->name) == 0) fn_8011B9B8(self->powers, 0xf, 0, lbl_803A2A38[i].amount);
            return;
        case 9:
            fn_8011B9B8(self->powers, 0xf, 0, 10.0f);
            return;
        case 10:
            for (int i = 10; i < 20; i++)
                if (strcasecmp(lbl_803A2A38[i].name, it->name) == 0) {
                    fn_8011B9B8(self->powers, 0x10, 0, lbl_803A2A38[i].amount);
                    return;
                }
            fn_8011B9B8(self->powers, 0x10, 0, 10.0f);
            return;
        case 0xb:
            for (int i = 20; i < 30; i++)
                if (strcasecmp(lbl_803A2A38[i].name, it->name) == 0) {
                    fn_8011B9B8(self->powers, 0x11, 0, lbl_803A2A38[i].amount);
                    return;
                }
            fn_8011B9B8(self->powers, 0x11, 0, 10.0f);
            return;
        case 0xc:
            done = 1;
            if (it->count <= 0x1f) fn_8011B9B8(self->powers, 0x12, 1 << it->count, 1.0f);
            else fn_8011B9B8(self->powers, 0x13, 1 << (it->count - 0x20), 1.0f);
            return;
        case 0x10:
            PersistentData__AddValue(&gGame->store, "riftPieces", "", Level(), 1);
            CEventDispatcher_Send(gEvents, 0x8011c, 0, 0, 0);
            fn_8011B9B8(self->powers, 0x16, 0, 1.0f);
            break;
        case 2:
        case 0xe:
            if ((self->state == 11 && fn_8013D230(self->fighter) == 1) || self->powers->Busy()) {
                *taken = 0;
                return;
            }
            if (!it->Has(0x20000) && !it->Has(0x40000)) {
                if (!fn_8011B9B8(self->powers, it->type->item, it->count, 1.0f)) {
                    *taken = 0;
                    return;
                }
            }
            fn_8011B8B0(self->powers, 1);
            self->Hold(it);
            switch (it->kind) {
            case 2:
                PersistentData__AddValue(&gGame->store, "tiki", "", Level(), 1);
                if (PersistentData__TallyDataByNameImpl(&gGame->store, "tiki") == 1) CActor_SetAnimScriptVarInt(self, "bPostPickupVO", 1, 0);
                break;
            case 0xe:
                PersistentData__AddValue(&gGame->store, "bolahead", "", Level(), 1);
                break;
            }
            self->act.Start(1);
            self->act.SetKind(it->kind);
            fn_8011C600(self->powers);
            self->f64d4 = 0;
            if (self->state == 11) {
                PORT_TEMP0(S32, act);
                self->listener->Active(&act);
                if (act) {
                    ground = self->pos;
                    q.f1c = lbl_80405C28;
                    q.Above(ground, 0.5f);
                    if (Cast(&q)) ground.y = q.ray.hit.y;
                    SetY(self->pos, ground.y);
                }
            }
            return;
        default:
            if (!done) fn_8011B9B8(self->powers, it->type->item, it->count, it->type->amount);
            return;
        }
    } else if (it->type->flags & 8) {
        int ok = 1;
        if (self->state == 4) ok = 0;
        if (self->state == 11 && fn_8013D230(self->fighter) == 1) ok = 0;
        if (!self->powers->Free()) ok = 0;
        if (!(it->f58c <= 0.5f) && (it->type->flags & 0x800)) ok = 0;
        if (ok) {
            fn_8011B8B0(self->powers, 1);
            self->Hold(it);
            fn_8009C0C4(it, 0.0f);
            if (it->f63c) fn_80118F90(self, it);
            fn_8011C600(self->powers);
            *taken = 1;
            if (it->type->flags & 0x100) self->f64d8 = 0;
        }
    }
}
