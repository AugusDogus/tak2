#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0 PPC_RET=fn_80084FD0=1,fn_8008640C=0x2a,fn_8023BD8C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000,a1=0x92500000,a2=0x92600000,a5=0 PPC_POKE=0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92700000=0x35,0x92700040=0x40,0x92700060=1 PPC_RET=fn_80084FD0=1,fn_8008640C=0x2a,fn_8023BD8C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000,a1=0x92500000,a2=0x92600000,a5=0x92800000 PPC_POKE=0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92700000=0x27,0x926005bf8=0x92620000,0x926201b8=0x1a,0x92800000=0,0x92800004=0,0x92800008=0 PPC_RET=fn_80084FD0=1,fn_8008640C=0x10
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000,a1=0x92500000,a2=0x92600000,a5=0x92800000 PPC_POKE=0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92700000=0x27,0x92605bf8=0x92620000,0x926201b8=0x1a,0x92800000=0,0x92800004=0,0x92800008=0 PPC_RET=fn_80084FD0=1,fn_8008640C=0x10
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000,a1=0x92500000,a2=0x92600000,a5=0 PPC_POKE=0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=1,0x803C5D60=0,0x92606374=0,0x92700000=0x25,0x92605bf8=0x92620000,0x926201b8=0 PPC_RET=fn_80084FD0=1,fn_8008640C=0x10 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000,a1=0x92500000,a2=0x92600000,a5=0,a8=0x92900000 PPC_POKE=0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0,0x9270004c=5,0x803C5D5C=0,0x803C5D60=0,0x92606374=0,0x92700000=0x2a,0x9270003c=0x41200000,0x92900004=0x42c80000 PPC_RET=fn_80084FD0=1,fn_8008640C=0x10 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000,a7=0x92a00000 PPC_POKE=0x92500000=0x92700000,0x92600080=0x92610000,0x92610108=0x10,0x9270004c=5,0x803C5D5C=1,0x92a00000=0 PPC_RET=fn_80084FD0=1
// ppcdiff-run: PPC_RET=fn_80084FD0=0 PPC_POKE=0x803C5D5C=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a5=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
// Shot spawn data filled by fn_80084FD0: +0x18 aim direction.
struct Muzzle { char pad[0x18]; Vec3f dir; char pad2[4]; };
extern "C" {
extern TypeId lbl_803C5D5C[];            // player type
unsigned fn_8008640C(char*);
int fn_8011551C(char*);
int fn_8023BD8C(char*, int);
void fn_8011E308(char*, int);
void fn_80086358(char*, int);
int fn_80084FD0(char*, char*, int, Muzzle*, void*, Vec3f*, int, S32*);
void fn_80080810(char*, void*, Vec3f*, Vec3f*, Vec3f*, char*, char*, Vec3f*, int);
void fn_80084C18(char*);
}
static inline bool IsType(char* o, TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }

// Fire weapon w for owner o: a player holding a special ammo type (0x29-0x2c) that it cannot
// use here just plays the "no" sound; otherwise get the muzzle (fn_80084FD0), check the owner's
// rank (+0x80 -> +0x108) against the weapon's (+0x4c) unless forced, build the launch velocity
// (given direction, else the muzzle direction; weapon offset +0x50, speed +0x5c * power, owner
// velocity if +0x60), apply per-type launch tweaks (lobbed types raise the launch speed until
// the target height is reachable under gravity +0x3c) and spawn the projectile (owns its literals).
extern "C" void fn_80080F60(char* w, char* o, int a5, int, Vec3f* dirp, int a8, S32* force, Vec3f* tgt,
                            float power, int extra)
{
    int fired = 0;
    int tag = 0;
    if (IsType(o, lbl_803C5D5C) && !F(int, o, 0x6374)) {
        char* inv = o + 0x5c4c;
        char* st = o + 0x5bfc;
        unsigned ammo = fn_8008640C(inv);
        int special = 0;
        if (ammo <= 0x2c) special = ammo > 0x28;
        if (special && !fn_8023BD8C(o, fn_8011551C(o))) {
            fn_8011E308(st, 0);
            fired = 1;
            fn_80086358(inv, 0x6a);
            F(int, st, 0x3a4) = fired;
            return;
        }
    }
    Muzzle mz;
    char b38[0x28];
    Vec3f start;
    if (!fn_80084FD0(w, o, a5, &mz, b38, &start, a8, &tag)) return;
    char* d = F(char*, w, 0);
    if (F(unsigned short, F(char*, o, 0x80), 0x108) <= F(unsigned, d, 0x4c) && !*force) return;
    Vec3f v;
    Vec3f z;
    if (!dirp) {
        z = mz.dir;
        v = z;
        v.Normalize();
    } else {
        v = *dirp;
        if (__builtin_fabsf(v.x) < 1e-7f && __builtin_fabsf(v.y) < 1e-7f && __builtin_fabsf(v.z) < 1e-7f) {
            v.x = 0.0f;
            v.y = 1.0f;
            v.z = 0.0f;
        }
    }
    if (F(unsigned, d, 0x40) & 0x40) v.y = 0.0f;
    v += F(Vec3f, d, 0x50);
    v *= F(float, d, 0x5c) * power;
    if (F(int, d, 0x60)) v += F(Vec3f, o, 0x64);
    if (F(int, d, 0) == 0x35) {
        v *= 5.0f;
        start.y = F(float, o, 0x38) + 0.5f;
        v.y = 0.6f;
    }
    int k = F(int, d, 0);
    if (k == 0x27 || k == 0x24 || k == 0x25 || k == 0x26 || k == 0x28) {
        if (IsType(o, lbl_803C5D5C)) {
            int m = F(int, F(char*, o, 0x5bf8), 0x1b8);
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
    if ((unsigned)(F(int, d, 0) - 0x29) <= 3) {
        float dy = tgt->y - start.y;
        for (;;) {
            float g = -F(float, d, 0x3c);
            if (!(v.y * v.y - (g + g) * dy < 0.0f)) break;
            v.y += 1.0f;
        }
    }
    z.x = 0.0f;
    z.z = 0.0f;
    z.y = 0.0f;
    fn_80080810(d, b38, &start, &v, &z, o, w, tgt, extra);
    fn_80084C18(w);
}
