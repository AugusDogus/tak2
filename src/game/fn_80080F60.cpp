#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float sqrtf(float x);
inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void SetY(float v) { y = v; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return sqrtf((*this * *this).Ref().Sum()); }
    void Normalize() {
        float l = Length();
        if (!IsZero(l, 1.0f)) *this *= 1.0f / l;
    }
};
struct Mtx33 {
    F32 m[9];
    Vec3f Dir() const { return Vec3f(m[6], m[7], m[8]); }
};
struct TypeId { U32 value, mask; };
struct Def {                             // weapon definition
    S32 type;
    char pad4[0x3c - 4];
    F32 gravity;
    U32 flags;
    char pad44[0x4c - 0x44];
    U32 rank;
    Vec3f offset;
    F32 speed;
    S32 addOwnerVel;
};
struct Link { char pad[0x108]; U16 rank; };
struct Owner {
    U32 type;
    char pad4[0x34 - 4];
    Vec3f pos;
    char pad40[0x64 - 0x40];
    Vec3f vel;
    char pad70[0x80 - 0x70];
    GP(Link) link;
    const Vec3f& Vel() const { return vel; }
};
struct Weapon { GP(Def) def; };
extern "C" {
extern TypeId kClass_Avatar[];            // player type
unsigned fn_8008640C(char*);
int fn_8011551C(char*);
int fn_8023BD8C(char*, int);
void fn_8011E308(char*, int);
int fn_80086358(char*, int);
int fn_80084FD0(Weapon*, char*, int, Mtx33*, Mtx33*, Vec3f*, int, S32*);
int fn_80080810(Def*, Mtx33*, Vec3f*, Vec3f*, const Vec3f&, char*, Weapon*, Vec3f*, int);
int fn_80084C18(Weapon*);
}
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }

// Fire weapon w for owner o: a player holding a special ammo type (0x29-0x2c) that it cannot
// use here just plays the "no" sound; otherwise get the muzzle (fn_80084FD0), check the owner's
// rank (+0x80 -> +0x108) against the weapon's (+0x4c) unless forced, build the launch velocity
// (given direction, else the muzzle direction; weapon offset +0x50, speed +0x5c * power, owner
// velocity if +0x60), apply per-type launch tweaks (lobbed types raise the launch speed until
// the target height is reachable under gravity +0x3c) and spawn the projectile (owns its literals).
extern "C" void fn_80080F60(Weapon* w, char* o, int a5, int, Vec3f* dirp, int a8, S32* force,
                            float power, Vec3f* tgt, int extra)
{
    int fired = 0;
    S32 tag = 0;
    if (IsType(o, kClass_Avatar) && !F(S32, o, 0x6374)) {
        char* inv = o + 0x5c4c;
        char* st = o + 0x5bfc;
        unsigned ammo = fn_8008640C(inv);
        int special = 0;
        if (ammo <= 0x2c) special = ammo > 0x28;
        if (special && !fn_8023BD8C(o, fn_8011551C(o))) {
            fn_8011E308(st, 0);
            fired = 1;
            fn_80086358(inv, 0x6a);
            F(S32, st, 0x3a4) = fired;
            return;
        }
    }
    Mtx33 mz;
    Mtx33 rot;
    Vec3f start;
    if (!fn_80084FD0(w, o, a5, &mz, &rot, &start, a8, &tag)) return;
    if (((Owner*)o)->link->rank <= w->def->rank && !*force) return;
    Def* d = w->def;
    Vec3f v;
    if (!dirp) {
        v = mz.Dir();
        v.Normalize();
    } else {
        v = *dirp;
        if (__builtin_fabsf(v.x) < 1e-7f && __builtin_fabsf(v.y) < 1e-7f && __builtin_fabsf(v.z) < 1e-7f) v.Set(0.0f, 1.0f, 0.0f);
    }
    if (d->flags & 0x40) v.SetY(0.0f);
    v += d->offset;
    v *= d->speed * power;
    if (d->addOwnerVel) v += ((Owner*)o)->Vel();
    if (d->type == 0x35) {
        start.y = ((Owner*)o)->pos.y + 0.5f;
        v *= 5.0f;
        v.SetY(0.6f);
    }
    if (d->type == 0x27 || d->type == 0x24 || d->type == 0x25 || d->type == 0x26 || d->type == 0x28) {
        if (IsType(o, kClass_Avatar)) {
            int m = F(S32, F(char*, o, 0x5bf8), 0x1b8);
            int has = 1;
            if (!m) has = 0;
            if (has && m == 0x1a) {
                start.y -= 0.75f;
                goto tweaked;
            }
        }
        start.y += 0.3f;
    tweaked:;
    }
    if ((unsigned)(d->type - 0x29) <= 3) {
        float dy = tgt->y - start.y;
        float h;
        do {
            float g = -d->gravity;
            h = v.y * v.y - (g + g) * dy;
            if (h < 0.0f) v.y += 1.0f;
        } while (h < 0.0f);
    }
    fn_80080810(d, &rot, &start, &v, Vec3f(0.0f, 0.0f, 0.0f), o, w, tgt, extra);
    fn_80084C18(w);
}
