// ppcdiff-run: --sane PPC_POKE=0x803D5298=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92000000 PPC_POKE=0x803D5298=1,0x920000f0=0x92100000,0x92102824=0,0x920001c0=0
#include "port/types.h"
struct Mtx33 { F32 m[9]; };
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator*(const Mtx33& M) const {
        return Vec3f(x * M.m[0] + y * M.m[3] + z * M.m[6],
                     x * M.m[1] + y * M.m[4] + z * M.m[7],
                     x * M.m[2] + y * M.m[5] + z * M.m[8]);
    }
    Vec3f operator*=(const Mtx33& M) { *this = *this * M; return *this; }
};
struct Resources { S32 w; };
struct Launcher {
    char pad[0x50];
    Resources res;                       // +0x50
    char pad54[0x3a4 - 0x54];
    S32 count;                           // +0x3a4
    Vec3f offset;                        // +0x3a8
    char pad3b4[0x3c4 - 0x3b4];
    S32 w3c4;
    void SetOffset(Vec3f v) { offset = v; }
};
struct Player {
    char pad[0x40];
    Mtx33 rot;
    char pad64[0x5bfc - 0x64];
    Launcher launcher;                   // +0x5bfc
};
struct Settings { char pad[0x2824]; S32 grounded; };
struct Ride {
    GP(Player) owner;
    char pad4[0xf0 - 4];
    GP(Settings) set;
    char padf4[0x1c0 - 0xf4];
    F32 cooldown;                        // +0x1c0
    U32 flags;                           // +0x1c4
};
extern "C" {
extern struct { S32 on; S32 w[3]; } lbl_803D5298;
int fn_800862D4(Resources*, int);
int fn_80086358(Resources*, int);
void fn_8011E288(Launcher*, int);
void fn_8011E644(Launcher*);
int fn_801C0BA4(const char*, Player*, int);      // sound on an object
}
// Fires the player's (owner of s) projectile ability once (only with lbl_803D5298 set, off surfaces, +0xf0 ->
// +0x2824, and while the cooldown +0x1c0 is 0): sound, the launcher sub-object (owner +0x5bfc, its resource list
// at +0x5c4c) is loaded with item 0x36 and count 10, reset, aimed 4.25 units ahead of the owner (matrix +0x40;
// offset kept at owner +0x5fa4), its +0x3c4 cleared and started; the cooldown becomes 1 and flag 0x10000000 of
// +0x1c4 is set.
extern "C" void fn_8015CA54(Ride* s)
{
    if (lbl_803D5298.on != 0 && s->set->grounded == 0 && s->cooldown == 0.0f) {
        Vec3f v(0.0f, 0.0f, 4.25f);
        fn_801C0BA4("egg_squirt1", s->owner, 0);
        int n = 10;
        fn_800862D4(&s->owner->launcher.res, 0x36);
        Launcher* l = &s->owner->launcher;
        fn_80086358(&l->res, 0x36);
        l->count = n;
        fn_8011E288(&s->owner->launcher, 0);
        v = v * s->owner->rot;
        s->owner->launcher.SetOffset(v);
        s->owner->launcher.w3c4 = 0;
        fn_8011E644(&s->owner->launcher);
        s->flags |= 0x10000000;
        s->cooldown = 1.0f;
    }
}
