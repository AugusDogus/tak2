#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Pool;
struct Mark;
struct Chunk { GP(Pool) pool; S32 prev, self, end; };   // block header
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
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { hits = 0; vt = lbl_80344E50; pool = p; }
    Result() { pool = 0; hits = 0; vt = lbl_80344E50; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result; }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}
struct Flags {
    U32 v;
    Flags() { v = 0; }
    Flags(U32 x) { v = x; }
    void Insert(U32 val, U32 mask) { v = (v & ~mask) | (val & mask); }
};
struct Bits { S32 v; };   // collision layers
struct EntityId { S32 w[4]; };
extern "C" {
extern EntityId kClass_68000000;
extern Bits kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000, kLayer10000000;
extern U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
struct World;
extern GP(World) gCollision;
struct Entity;
void CCollisionMgr_Cast(World*, Result*, Pool*, Entity*);
void CQuery__dtor(void*, int);
}
struct Shape;
struct ShapeList { char pad[0x18]; S32 count; S32 f1c; GP(GP(Shape)) items; };
struct Entity {
    EntityId id;
    S32 f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Shape) f28;
    GP(Shape) f2c;
    GP(void) vt;
    Entity(const EntityId& i, void* table)
    {
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone.v;
        f14 = kLayerAll.v;
        f18 = kLayerNone.v;
        f1c = kLayerNone.v;
        f20 = kLayerNone.v;
        f24 = 1;
        f28 = 0;
        f2c = 0;
        vt = table;
    }
};
struct Filter {
    GP(void) vt;
    GP(Shape) shape;
    Filter() { vt = lbl_80344E68; shape = 0; }
    void Set(Shape* s) { shape = s; }
};
struct Query : Entity {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(void* table) : Entity(kClass_68000000, CQuery__vtable)
    {
        f10 |= kLayer20000000.v;
        list = 0;
        owned = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
        vt = table;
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
                if (n == 1) f28 = list->items[0];
                else f28 = 0;
            }
        }
    }
    void SetShape(Shape* s)
    {
        f24 = 0;
        f34 = 1;
        f2c = s;
        filter.Set(s);
    }
    void Destroy(int) asm("CQuery__dtor");
};
static inline void SetBits(U32& f, U32 v, U32 m) { f = (f & ~m) | (v & m); }
static inline U32 Ins(U32 f, U32 v, U32 m) { return (f & ~m) | (v & m); }
static inline U32 DefaultFlags()
{
    U32 v = Ins(0, lbl_80406FBC, lbl_80406FD4);
    v = Ins(v, lbl_80406FAC, lbl_80406FD0);
    return Ins(v, lbl_80406FC0, lbl_80406FD8);
}
struct Shape {
    S32 kind;
    Vec3f start, dir;
    U32 flags;
    F32 lo, hi;
    char pad[8];
    S32 hit;
    Vec3f point;
    Shape(U32 f)
    {
        kind = 1;
        start.Set(0.0f, 0.0f, 0.0f);
        dir.Set(1.0f, 0.0f, 0.0f);
        lo = 0.0f;
        hi = 1.0f;
        flags = f;
        hit = 0;
    }
};
struct QueryXZ : Query {
    Shape shape;
    QueryXZ() : Query(lbl_80384B20), shape(DefaultFlags())
    {
        SetShape(&shape);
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
struct TypeId { U32 value, mask; };
struct Creature;
struct Player;
struct Brain {                               // message receiver; the vtable pointer is at +4
    S32 f0;
    VS8(a) VS8(b) VS5(c) virtual void Message(int msg, void* data, Creature* from);
};
struct State {
    S32 f0;
    VS8(a) VS3(b) virtual void Effect(const Vec3f& pos, const Vec3f& dir, int kind, int b, int c, float f1, float f2);
};
struct Listener { S32 f0; virtual void Get(void** data); };
struct Fighter {                             // state object 11
    char p0[0xac8]; char list[0x10d4 - 0xac8]; Brain brain; char p10dc[0x2824 - 0x10dc]; S32 snapped;
    Brain* Receiver() { return &brain; }
};
struct Creature {
    U32 type; char p4[0x30];
    Vec3f pos; char p40[0x24]; Vec3f vel, spin;      // 0x34, 0x64, 0x70
    char p7c[4]; GP(char) model; char p84[0x110];
    char events[0x68]; S32 kind; char p200[0x5000];  // 0x194, 0x1fc
};
struct Powers { char p0[0x1b8]; S32 mode; };
struct CamMgr { char p0[0x70]; char modes[0x10]; };
extern "C" int fn_80146D00(char*, int);
struct Actions { S32 f0, f4; char machine[0x244]; Vec3f goal; F32 dist; char p25c[0x20]; GP(void) target;
    void Follow(void* c) { fn_80146D00(machine, 13); target = c; }
};
struct PlayerBase {
    U32 type; char p4[0x24]; GP(Creature) f28; char p2c[4];
    VS8(a) VS8(b) VS1(c) virtual void Leave();
};
struct Player : PlayerBase {
    Vec3f pos; char p40[0x24]; Vec3f vel, spin; char p7c[4]; GP(Creature) model;
    char p84[8]; S32 maxHealth, health; char p94[0xc]; GP(char) fa0; char pa4[0xb8];
    GP(Vec3f) center; char p160[0x7c]; U32 flags; char p1e0[0x40]; F32 radius; char p224[0x108];
    S32 state; char p330[0xac]; GP(Listener) listener; char p3e0[0x28];
    GP(Brain) brain;                                 // 0x408
    GP(State) states[11]; GP(Fighter) fighter;       // 0x40c, 0x438
    char p43c[0xd18]; Actions act; char p13d4[0x47cc];   // 0x1154
    S32 f5ba0, f5ba4; GP(Creature) f5ba8; char p5bac[0x18]; GP(CamMgr) cam; char p5bc8[0x30]; GP(Powers) powers;
    char p5bfc[0x500]; S32 slot; char p6100[0x90]; Vec3f start; char p619c[0xe4]; F32 startYaw; char p6284[0x4c];
    S32 hasStart; char p62d4[0x90]; GP(Creature) held; char p6368[0x148]; S32 f64b0, f64b4; char p64b8[0x20];
    GP(Creature) f64d8; char p64dc[0x2c]; S32 f6508, f650c, f6510; char p6514[0x10]; S32 f6524; char p6528[0x10];
    F32 f6538; char p653c[0x208]; GP(void) f6744;
    GP(State) Current() { return states[state]; }
};
struct Nearest { Vec3f pos; F32 dist; GP(Player) who; };
struct Blast { S32 f0, kind; Vec3f pos; F32 radius; S32 f18; F32 power; S32 on; };
struct Mtx44 { F32 m[16]; Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); } };
struct Marker { char p0[0x10]; Mtx44 mtx; };
struct Request { char p0[0x20]; GP(Player) found; };
struct LevelInfo { S32 f0, world; };
struct Hud { char p0[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS4(q) virtual void Refresh(); };
struct Game { char p0[0x3a0]; GP(LevelInfo) info; char p3a4[0x34e8]; GP(Hud) hud; };
struct World1 { char p0[0x20]; char name[0x20]; };
struct Save { char p0[0x15c]; char store[0x5010]; char hint[0x334]; GP(World1) level; };
struct WorldDef { char p0[0x2c]; S32 power; char p30[4]; };
extern "C" {
extern GP(Game) gWorld;
extern GP(void) gConsole;                // log
extern GP(Save) gGame;
extern char gEvents[];                  // message hub
extern Vec3f lbl_803D6148;                   // default direction
extern TypeId lbl_803C5E7C[];
extern F32 lbl_80406F68, lbl_80406F88, lbl_80406F8C;   // pi, degrees to radians, radians to degrees
extern WorldDef gLevels[];
extern char gVoiceOver[], gDataPath[];
extern GP(const char) lbl_803A2BA0[];
float atan2f(float, float);             // atan2f
void fn_8010C340(Player*, void*, Creature*);
void fn_8010F268(Player*);
void fn_80115880(Player*, float);
int fn_8013D230(Fighter*);
void fn_80130A3C(Fighter*, Creature*);
void fn_801E3D78(Creature*, int);
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);
void fn_80208F18(Creature*, Creature*, int, float);
void CEventDispatcher_Send(void*, int, void*, void*, void*);
int fn_80115E5C(Player*, const char*, float);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
void CActor_MarkForDeath(Player*, float);
void fn_8010F7AC(Player*, int);
void fn_8011BDD8(Powers*, int);
void fn_8015C6EC(char*, Creature*);
Creature* fn_8010F4E0(Player*);
void fn_8010F520(Player*, int);
void fn_801115D8(Player*);
void fn_80118760(Player*, Vec3f*, F32*);
void CmdCon__PrintNotify(void*, const char*, ...);
Game* fn_80066874(void);
void fn_8006CBE0(Game*, int);
char* CameraList_Find(char*, int);
void fn_800FC350(char*);
int fn_80146D00(char*, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
void fn_80115A54(Player*, float);
void fn_8011B154(Powers*, int, float);
char* ParticleEmitter_Create(const char*, Vec3f*, Vec3f*, int, int, int, int, int, int);
int fn_80294D88(char*, float);
void BoneChainSet__DeactivateAll(char*);
void fn_801309CC(Fighter*);
void fn_801309F8(Fighter*, Creature*);
int ts_GetCurrentScript(void*, int);
int fn_8002F420(Request*, Player*);
void DebugPrintf(const char*, ...);
void fn_80117C80(Player*);
void fn_801198E4(Player*, int);
Creature* CAvatar_GetMount(State*);
char* ScriptGetVariableString(void*, int, const char*, S32*);
Vec3f* NamedPoint__FindByName(void*, const char*, int);
void fn_8010F408(Player*, const Vec3f&, float);
void Heap_DeleteArray(void*);
int strcasecmp(const char*, const char*);   // strcmp
void fn_800557AC(char*);
void CGameMgr_ShowHint(char*, int, float, int);
void fn_8003371C(void*, const char*, int);
int CPersistentData_GetInt(char*, const char*);
void fn_8010C1D0(Player*, int, int);
void fn_80052118(int, int);
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float DistSq(const Vec3f& a, const Vec3f& b) { return LenSq((a - b).Ref()); }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline char* Events(Creature* c) { return c ? c->events : 0; }
// start and direction of the ray; `s` and `d` are the shape's own vectors
static inline void PutDown(Vec3f& s, Vec3f& d, float x, float y, float z, float a, float b, float c)
{
    s.y = y;
    d.Set(a, b, c);
    s.x = x;
    s.z = z;
}
static inline void DefaultRay(Vec3f& s, Vec3f& d) { PutDown(s, d, 0.0f, lbl_80405900, 0.0f, 0.0f, -1.0f, 0.0f); }
static inline void RayFrom(Vec3f& s, Vec3f& d, const Vec3f& p)
{
    s.y = p.y;
    d.Set(0.0f, -1.0f, 0.0f);
    s.x = p.x;
    s.z = p.z;
}

static inline unsigned Id(int msg) { return (U16)msg; }   // the high half holds flags
static inline const Vec3f& PosOf(const Creature* c) { return c->pos; }
static inline const Vec3f& PosOf(const Player* c) { return c->pos; }
// Player message handler.
extern "C" void fn_8010D404(Player* self, int msg, void* data, Creature* from)
{
    switch (Id(msg)) {
    case 0x74:
        fn_8010C340(self, data, from);
        break;
    case 0: {                                // nearest-player query
        Nearest* q = (Nearest*)data;
        float d2 = DistSq(self->pos, q->pos);
        if (!q->who || !(d2 >= q->dist)) {
            q->who = self;
            q->dist = d2;
        }
        break;
    }
    case 0x10:
        fn_8010F268(self);
        self->Leave();
        break;
    case 1:
        self->f64b0++;
        self->f64b4 = 1;
        break;
    case 2:
        self->f64b0--;
        self->f64b4 = 1;
        break;
    case 0x15: {                             // blast
        Blast* b = (Blast*)data;
        float d2;
        {
            Vec3f d = self->pos - b->pos;
            Vec3f force;                     // unused, but it has a stack slot in the original
            d2 = (d * d).Ref().Sum();
        }
        if (!(d2 >= b->radius * b->radius)) {
            float power = b->power;
            float up = 7.0f;
            if (!(d2 <= b->radius * b->radius)) {
                up = 3.0f;
                power *= 0.5f;
            }
            if (b->kind == 0x67 && Y(b->pos) + 0.5f < Y(self->pos)) break;
            if (!b->on) up = 0.0f;
            Vec3f dir = b->pos - *self->center;
            if (!Normalize(dir)) dir = lbl_803D6148;
            self->Current()->Effect(b->pos, dir, 0x44, -1, 0, up, power);
        }
        break;
    }
    case 0xad: {
        Vec3f dir = PosOf(from) - *self->center;
        if (!Normalize(dir)) dir = lbl_803D6148;
        if (self->state == 11 && fn_8013D230(self->fighter) == 1) {
            self->brain->Message(0x1002b, self->held, (Creature*)self);
            fn_801E3D78(self->held, 0);
            unsigned char node;
            CActor_GetBoneMatrix(from, "nose", &node);
            fn_80208F18(self->held, from, node, 0.5f);
            CEventDispatcher_Send(gEvents, 0x2002a, 0, from, Events(self->held));
            CEventDispatcher_Send(gEvents, 0x200f0, 0, self->held, Events(from));
        } else if (self->state == 11) {
            fn_80130A3C(self->fighter, from);
            CEventDispatcher_Send(gEvents, 0x200f0, 0, self, Events(from));
        }
        break;
    }
    case 0xc1: {
        Vec3f dir = PosOf(from) - *self->center;
        if (!Normalize(dir)) dir = lbl_803D6148;
        self->Current()->Effect(from->pos, dir, -1, -1, 0, 0.0f, 0.1f);
        break;
    }
    case 0xcf: {
        Vec3f dir = PosOf(from) - *self->center;
        if (!Normalize(dir)) dir = lbl_803D6148;
        fn_80115880(self, -0.2f);
        break;
    }
    case 0x17:
        self->listener->Get(&data);
        break;
    case 0x21: {
        bool dead = false;
        if (self->maxHealth && self->health <= 0) dead = true;
        if (!dead) {
            fn_80115E5C(self, "fall_to_death", 1.0f);
            CActor_SetAnimScriptVarInt(self, "falling_to_death", 1, 0);
        }
        if (self->held) self->brain->Message(msg, self->held, from);
        else self->brain->Message(msg, 0, from);
        if (data) CActor_MarkForDeath(self, *(F32*)data);
        else CActor_MarkForDeath(self, 0.5f);
        fn_8010F7AC(self, 0);
        break;
    }
    case 0x22:
        self->flags |= 1;
        break;
    case 0x23:
        if (from == self->f64d8) {
            self->f64d8 = 0;
            fn_8011BDD8(self->powers, 0);
        }
        if (from == self->held) {
            self->brain->Message(0x1002b, from, (Creature*)self);
            self->held = 0;
        }
        if ((from->type & lbl_803C5E7C->mask) == lbl_803C5E7C->value && from->kind == 0xba) fn_8015C6EC(self->fighter->list, from);
        if (from == self->f28) self->f28 = 0;
        if (from == fn_8010F4E0(self)) fn_8010F520(self, 0);
        self->brain->Message(msg, data, from);
        break;
    case 0xf3:
        self->f5ba0 = data != 0;
        break;
    case 0x56:
        fn_801115D8(self);
        break;
    case 0x65:
        if (data) {
            Marker* m = *(Marker**)data;
            Vec3f start;
            F32 yaw;
            fn_80118760(self, &start, &yaw);
            CmdCon__PrintNotify(gConsole, "StartCoord: %f, %f, %f Heading %f", start.x, Y(start), Z(start), yaw);
            if (m) {
                Vec3f goal;
                goal = m->mtx.Pos();
                float deg = 0.0f;
                deg = Atan2(m->mtx.m[8], m->mtx.m[10]) * lbl_80406F8C;
                CmdCon__PrintNotify(gConsole, "Destination: %f, %f, %f Heading %f", goal.x, goal.y, goal.z, deg);
                self->hasStart = 1;
                self->start = goal;
                self->startYaw = deg * lbl_80406F88;
                switch (gWorld->info->world) {
                case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x15: case 0x30:
                    CEventDispatcher_Send(gEvents, 0x2005d, &goal, self, 0);
                    break;
                }
            }
        }
        break;
    case 0x66:
        CmdCon__PrintNotify(gConsole, "EVENT_AVATAR_TRIGGER_CHECKPOINT");
        if (self->hasStart == 1) {
            fn_8006CBE0(fn_80066874(), self->slot);
            switch (gWorld->info->world) {
            case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x15: case 0x30:
                CEventDispatcher_Send(gEvents, 0x200ef, 0, 0, 0);
                break;
            }
            fn_800FC350(CameraList_Find(self->cam->modes, 10));
        }
        break;
    case 0x57:
        fn_80146D00(self->act.machine, 10);
        CAvatar_StartAnimation(self, 0x102, 1, 1, 0, 1);
        break;
    case 0x8d: {
        Creature* c = (Creature*)data;
        float y = Y(self->pos);
        self->pos = c->pos;
        SetY(self->pos, y);
        self->act.Follow(c);
        break;
    }
    case 0x75:
        self->act.goal = *(Vec3f*)data;
        self->act.dist = 6.0f;
        fn_80146D00(self->act.machine, 12);
        CAvatar_StartAnimation(self, 0x2800, 1, 1, 0, 1);
        break;
    case 0x8a: {
        fn_80115A54(self, self->radius);
        fn_8011B154(self->powers, 0, -10.0f);
        char* fx = ParticleEmitter_Create("GainHealth", &self->pos, &self->vel, 0, 0, 0, 0, 0, -1);
        if (fx) fn_80294D88(fx, 2.0f);
        break;
    }
    case 0x70:
        self->f6538 = 1.0f;
        BoneChainSet__DeactivateAll(self->fa0);
        break;
    case 0xa7: case 0xa8: case 0xa9: case 0xaa: case 0xab:
        if (self->state == 11) self->fighter->Receiver()->Message(msg, data, from);
        break;
    case 0xca:
        self->f6744 = data;
        break;
    case 0xcc:
        CAvatar_StartAnimation(self, 0x4304, 1, 1, 0, 1);
        break;
    case 0x68:
        if (fn_80066874()->info->world > 0x18 && fn_80066874()->info->world <= 0x1b) self->brain->Message(msg, data, from);
        break;
    case 0xd5:
        if (self->state == 11) {
            Fighter* f = self->fighter;
            if (fn_8013D230(f) == 0) {
                Vec3f d = PosOf(self) - PosOf(from);
                if (!(LenSqXZ(d) >= 2.25f)) {
                    int snap = 1;
                    if (!f->snapped) {
                        snap = 0;
                        PORT_TEMP0(QueryXZ, q);
                        q.Update();
                        Vec3f& st = q.shape.start;
                        Vec3f& di = q.shape.dir;
                        q.shape.hi = lbl_80405908;
                        DefaultRay(st, di);
                        q.shape.lo = 0.0f;
                        SetBits(q.shape.flags, lbl_80406FBC, lbl_80406FD4);
                        SetBits(q.shape.flags, lbl_80406FAC, lbl_80406FD0);
                        SetBits(q.shape.flags, lbl_80406FC4, lbl_80406FD8);
                        q.f14 = kLayerC0000000.v;
                        RayFrom(st, di, self->pos);
                        if (Cast(&q)) {
                            if (!(__builtin_fabsf(q.shape.point.y - Y(from->pos)) >= 0.2f)) {
                                SetY(self->pos, q.shape.point.y);
                                snap = 1;
                                f->snapped = 1;
                            }
                        }
                        q.Destroy(2);
                    }
                    if (snap) {
                        Zero(self->vel);
                        Zero(self->spin);
                        CEventDispatcher_Send(gEvents, 0x200d6, 0, self, Events(from));
                        fn_801309CC(self->fighter);
                    }
                }
            }
        }
        break;
    case 0xda:
        fn_801309F8(self->fighter, from);
        break;
    case 0xd9: {
        Vec3f dir = PosOf(from) - *self->center;
        if (!Normalize(dir)) dir = lbl_803D6148;
        float power = *(F32*)data;
        fn_80115880(self, power);
        self->Current()->Effect(from->pos, dir, -1, -1, 0, 0.0f, power);
        break;
    }
    case 0xf9:
        if (data) {
            CAvatar_StartAnimation(self, 0x2300, 0, 1, 0, 1);
            fn_80115880(self, -0.05f);
        } else if ((S16)ts_GetCurrentScript(self->model, 0) == 0x2300) {
            CAvatar_StartAnimation(self, 0x101, 0, 1, 0, 1);
        }
        break;
    case 0xdc:
        if (from != self->model) {
            Request* r = (Request*)data;
            if (fn_8002F420(r, self)) r->found = self;
        }
        break;
    case 0xfe:
        if (self->powers->mode == 10) fn_8010F7AC(self, 1);
        break;
    case 0x102:
        self->f5ba8 = from;
        break;
    case 0x103:
        self->f5ba8 = 0;
        gWorld->hud->Refresh();
        break;
    case 0x2b: case 0x2c: case 0x77: case 0x82: case 0xb3: case 0xb4: case 0xb5: case 0xb7: case 0xbd: case 0xfd:
    case 0x110: case 0x111: case 0x130: case 0x131: case 0x15e: case 0x15f:
        self->brain->Message(msg, data, from);
        break;
    case 0x11b:
        DebugPrintf("avatar shut off message\n");
        self->brain->Message(msg, data, from);
        break;
    case 0x12a:
        self->f6524 = (int)data;
        break;
    case 0x146:
        fn_80117C80(self);
        if (self->f6524 == 5) self->radius = 1.5f;
        break;
    case 0x147:
        fn_801198E4(self, gLevels[gWorld->info->world].power);
        break;
    case 0x12b:
        if (self->state == 4) {
            Creature* c = CAvatar_GetMount(self->states[4]);
            if (c && c->kind == 0x1a) {
                self->brain->Message(0x1002c, data, from);
                S32 owned;
                char* name = ScriptGetVariableString(from->model, 3, "TargetNamedPoint", &owned);
                if (name && *name) {
                    Vec3f* p = NamedPoint__FindByName(gDataPath, name, 0);
                    if (p) {
                        fn_8010F408(self, *p, 1.5f);
                        CEventDispatcher_Send(gEvents, 0x2012c, 0, self, 0);
                    }
                }
                if (owned && name) Heap_DeleteArray(name);
            }
        }
        break;
    case 0x95:
        if (strcasecmp(gGame->level->name, "shamanlevel") == 0) {
            int n = self->f6524;
            int item = 0;
            switch (n) {
            case 1: item = 0x36; break;
            case 2: item = 0x37; break;
            case 3: item = 0x38; break;
            case 4: item = 0x39; break;
            case 5: item = 0x3a; break;
            case 6: item = 0x3b; break;
            case 7: item = 0x3c; break;
            case 8: item = 0x3d; break;
            }
            fn_800557AC(gGame->hint);
            CGameMgr_ShowHint(gGame->hint, item, 6.0f, 1);
            if (n >= 1 && n <= 8) {
                fn_8003371C(gVoiceOver, lbl_803A2BA0[n - 1], 1);
                fn_80146D00(self->act.machine, 0x16);
            }
        }
        break;
    case 0x150:
        self->f6508 = CPersistentData_GetInt(gGame->store, "UnlockableFeatherColor") != 0;
        self->f650c = CPersistentData_GetInt(gGame->store, "UnlockableStrongerMagnet") != 0;
        self->f6510 = CPersistentData_GetInt(gGame->store, "UnlockableParticle") != 0;
        fn_8010C1D0(self, 0, 1);
        break;
    case 0x152:
        if (self->state == 7) CEventDispatcher_Send(gEvents, 0x200c3, 0, self, Events(from));
        break;
    case 0x159:
        fn_80052118(self->slot, 0);
        break;
    case 0x15a:
        fn_80052118(self->slot, 1);
        break;
    }
}
