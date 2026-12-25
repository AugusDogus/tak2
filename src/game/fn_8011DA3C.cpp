#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Actor;
struct Weapon;
struct Player;
struct RingRefA;
struct Hit {
    S32 kind;
    GP(Actor) actor;       // 0x04
    Vec3f pos;             // 0x08
    Vec3f normal;          // 0x14
    Vec3f f20;
    S32 surface;           // 0x2c
    char p30[0x18];
    Hit() { actor = 0; }
};
struct Fx { char p0[0xe8]; VS6(a) virtual void Play(int, int, int); };
struct Pad { GP(Fx) fx; };
struct Anim { char p0[0xf4]; S32 busy; int Busy() const { int r = 1; if (busy == 0) r = 0; return r; } };
struct Player { char p0[0x80]; GP(Anim) model; char p84[0x15c]; U32 flags; };
extern "C" {
Weapon* fn_800863A8(char* slots, int);
void fn_80078084(Weapon*, Vec3f*);       // hit sound and effect
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);     // animation event
Pad* fn_8010F250(Player*);
void* memset(void*, int, unsigned int);
void* CopyBytes(void*, const void*, ...) asm("memcpy");
void* memmove(void*, const void*, unsigned int);
}
struct WeaponDef { char p0[0x48]; VS1(a) virtual int State(); };
struct Weapon {
    GP(WeaponDef) def;
    char p4[0x4c];
    VS3(a)
    virtual int Trace(Player* owner, Hit* hit, RingRefA* list);
    virtual float Damage();
    virtual float Force();
};
struct Actor {
    char p0[0x30];
    VS6(a)
    virtual ~Actor();
    VS8(b) VS8(c) VS8(d) VS4(e)
    virtual int OnHit(Player* by, Weapon* w, Vec3f* pos, Vec3f* normal, float a, float b, char* xf, S32* res, int surface);
};
template <class T> struct Ring {
    typedef GP(T) E;
    GP(E) data;
    S32 count, cap, grow, clearOnFree;
    E& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    E& At(int k) { k = Wrap(k); return (*this)[k]; }
    void Insert(int i, const E& v)
    {
        if (count == cap) {
            int oldSize = count * 4;
            int newSize = (count + grow) * 4;
            E* nd = (E*)new char[newSize];
            if (!nd) return;
            if (data) {
                CopyBytes(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        E* d = data;
        E* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 4);
        d[i] = v;
        count++;
    }
    void Add(const E& v) { Insert(count, v); }
    void Clear() { if (clearOnFree && data) memset(data, 0, cap * sizeof(data[0])); count = 0; }
    void Free() { if (data) delete data; count = 0; cap = 0; data = 0; }
};
struct RingRefA {
    GP(Ring<Actor>) r;
    S32 owns;
    int Find(Actor* v)
    {
        if (!r) return -1;
        unsigned n = r->count;
        for (unsigned i = 0; i < n; i++)
            if (r->At(i) == v) return i;
        return -1;
    }
    void Add(Actor* v) { r->Add(v); }
    void Clear()
    {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) delete r->At(i);
        }
        r->Clear();
    }
    void Free() { Clear(); r->Free(); }
};
// Scoped allocation from the engine's stack-like pool. A PoolMark sits in the pool's mark list and owns one
// small node; releasing it unlinks the mark, destroys the node and gives its block back.
struct NodePool;
struct PoolMark;
struct PoolNode {
    GP(NodePool) pool;
    S32 prev;
    S32 self;
    S32 end;
    PoolNode() {}
    virtual ~PoolNode();
};
extern "C" PoolNode* fn_80181434(PoolNode* n, NodePool* p);   // constructor of the marker node
struct NodePool {
    GP(char) base;
    S32 f4;
    U32 size;
    S32 top;
    S32 last;
    U32 limit;
    char pad[0x30 - 0x18];
    GP(PoolMark) marks;
    char* Alloc(int n)
    {
        int off = top;
        if ((unsigned)(off + n) >= limit) return 0;
        PoolNode* p = (PoolNode*)(base + off);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return (char*)p;
    }
    void Free(PoolNode* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                PoolNode* p = (PoolNode*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((PoolNode*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((PoolNode*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind();
};
struct PoolMark {
    GP(PoolNode) node;
    GP(PoolMark) prev;
    GP(PoolMark) next;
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
    PoolMark() { Clear(); }
    void Release()
    {
        if (node) {
            NodePool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~PoolNode();
            p->Free(node);
            Clear();
        }
    }
    void Take(NodePool* p)
    {
        int off = p->top;
        PoolNode* n = (PoolNode*)p->Alloc(sizeof(PoolNode));
        if (n) {
            fn_80181434(n, p);
            node = n;
            prev = p->marks;
            next = 0;
            top = p->top;
            last = off;
            p->marks->next = this;
            p->marks = this;
        }
    }
    PoolMark(NodePool* p) { Clear(); Take(p); }
};
inline void NodePool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
struct World { S32 f0; NodePool pool; };
extern "C" GP(World) gCollision;
struct Holder {
    char p0[0x50];
    char slots[0x368];     // 0x50
    S32 hit;               // 0x3b8
    S32 on;                // 0x3bc
    char p3c0[0x14];
    S32 busy;              // 0x3d4
    RingRefA parts;        // 0x3d8
    GP(Player) pl;         // 0x3e0
};
// Melee hit processing for the player's weapon holder: the weapon in slot 1 is traced (+0x3b8 keeps the result); a new
// actor is added to the list +0x3d8, the hit event, sound and rumble are triggered and its hit handler is called.
// Unless +0x3d4 is set the list is emptied and freed afterwards, also without a weapon.
extern "C" void fn_8011DA3C(Holder* o)
{
    Weapon* w = fn_800863A8(o->slots, 1);
    if (w) {
        PORT_TEMP0(Hit, hit);
        o->hit = w->Trace(o->pl, &hit, &o->parts);
        if (o->hit) {
            if (o->on == 1) {
                PORT_TEMP(S32, res)(0);
                if (hit.actor) {
                    if (w->def->State() || o->parts.Find(hit.actor) == -1) {
                        PORT_TEMP(PoolMark, mark)(&gCollision->pool);
                        o->parts.Add(hit.actor);
                        if (!w->def->State()) {
                            fn_80078084(w, &hit.pos);
                            CActor_SetAnimScriptVarInt(o->pl, "meleeWeaponHit", 1, 0);
                            if (o->pl->model->Busy()) CActor_SetAnimScriptVarInt(o->pl, "meleeWeaponHit", 1, 1);
                            if (o->pl->flags & 8) fn_8010F250(o->pl)->fx->Play(500, 456, 0);
                            else if (o->pl->flags & 2) fn_8010F250(o->pl)->fx->Play(500, 406, 0);
                            else fn_8010F250(o->pl)->fx->Play(500, 336, 0);
                        }
                        if (hit.actor->OnHit(o->pl, w, &hit.pos, &hit.normal, w->Damage(), w->Force(), (char*)(Actor*)hit.actor + 0x64, &res, hit.surface)) {
                            if (w->def->State()) o->busy = 0;
                        }
                        mark.Release();
                        mark.Release();
                    }
                }
            } else {
                o->hit = 0;
            }
        }
        if (!o->busy) o->parts.Free();
    } else {
        o->parts.Free();
    }
}
