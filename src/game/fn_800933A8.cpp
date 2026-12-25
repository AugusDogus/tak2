#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Actor;
struct Weapon;
struct Holder;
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
extern "C" {
extern F32 lbl_80406F88;                 // random number
void fn_801E4F90(Holder*);
Weapon* fn_800863A8(char* slots, int);
float sinf(float);                // sinf
float cosf(float);                // cosf
void fn_800939F8(Holder*, int);
void fn_80078084(Weapon*, Vec3f*);
Vec3f CActor_GetBonePos(Holder*, int);
int ParticleEmitter_Create(const char*, Vec3f*, int, int, int, int, int, int, int);
int fn_80084CB0(Weapon*);
int ParticleEmitter_Kill(int);
int fn_800939F0(Holder*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
struct Clock { char p0[0x10]; S32 running; char p14[0x28]; S32 active; };
extern "C" Clock gTime;
struct WeaponDef { S32 type; char p4[0x44]; VS1(a) virtual int State(); };
struct RingRefA;
struct Weapon {
    GP(WeaponDef) def;
    char p4[0x4c];
    VS3(a)
    virtual int Trace(Holder* owner, Hit* hit, RingRefA* list);
    virtual float Damage();
    virtual float Force();
};
struct Actor {
    char p0[0x30];
    VS6(a)
    virtual ~Actor();
    VS8(b) VS8(c) VS8(d) VS4(e)
    virtual void OnHit(Holder* by, Weapon* w, Vec3f* pos, Vec3f* normal, float a, float b, char* xf, S32* res, int surface);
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
                memcpy(nd, data, oldSize);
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
struct Holder {
    char p0[0x250];
    S32 f250;
    char p254[0x50];
    F32 heading;           // 0x2a4
    char p2a8[0x324];
    char slots[0x1b8];     // 0x5cc
    S32 f784;              // 0x784
    char p788[0x1c];
    RingRefA parts;        // 0x7a4
    S32 effect;            // 0x7ac
    Vec3f effectPos;       // 0x7b0
    U8 bone;               // 0x7bc
};
// Per-frame update of a held weapon: trace it (Hit gets the actor it touches), register a new actor in the list +0x7a4 and
// call its hit handler; type 0x35 shows an effect at the muzzle, the others empty the list when fn_800939F0 is 0. With no
// weapon the effect and the list are released.
extern "C" void fn_800933A8(Holder* o)
{
    fn_801E4F90(o);
    if (!o->f250 || !gTime.active || !gTime.running) return;
    Weapon* w = fn_800863A8(o->slots, 1);
    if (w) {
        PORT_TEMP0(Hit, hit);
        if (w->Trace(o, &hit, &o->parts) && hit.actor) {
            do {
                if (!w->def->State() && o->parts.Find(hit.actor) != -1) break;
                if (w->def->type == 0x37) {
                    float h = o->heading;
                    float a = lbl_80406F88 * 225.0f + h;
                    hit.normal.Set(sinf(a), 0.0f, cosf(a));
                }
                o->parts.Add(hit.actor);
                PORT_TEMP0(S32, res);
                res = 0;
                hit.actor->OnHit(o, w, &hit.pos, &hit.normal, w->Damage(), w->Force(), (char*)(Actor*)hit.actor + 0x64, &res, hit.surface);
                if (o->f784) fn_800939F8(o, 0);
                if (!w->def->State()) fn_80078084(w, &hit.pos);

            } while (0);
        }
        if (w->def->type == 0x35) {
            const char* name = "Sphere";
            o->effectPos = CActor_GetBonePos(o, o->bone);
            Vec3f& p = o->effectPos;
            p.y += 0.1f;
            if (!o->effect) o->effect = ParticleEmitter_Create(name, &o->effectPos, 0, 0, 0, 0, 0, 0, -1);
            if (fn_80084CB0(w) && o->effect) {
                ParticleEmitter_Kill(o->effect);
                o->effect = 0;
            }
        } else if (!fn_800939F0(o)) {
            o->parts.Free();
        }
    } else {
        if (o->effect) {
            ParticleEmitter_Kill(o->effect);
            o->effect = 0;
        }
        o->parts.Free();
    }
}
