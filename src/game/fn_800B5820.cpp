// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x40000000,0x92100008=0x40400000,0x92000034=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x40800000,0x92100008=0x40400000,0x92000034=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40400000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0x40a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40000000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0xc0a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40000000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0x459c4000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40000000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0xc59c4000
#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    char p40[0x24]; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x2a4 - 0x84]; F32 yaw;
    char p2a8[0x374 - 0x2a8]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x7e4 - 0x538]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 f850;
    char p854[0x870 - 0x854]; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x910 - 0x8f0]; F32 targetY;
    char p914[4]; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    char p968[0x10]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    char pa24[0xa7c - 0xa24]; GP(void) group;
    char pa80[0x10]; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    int Anim() { return model->st->id; }
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
float fn_8018C24C(float, float);         // atan2f
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
extern "C" void fn_800B5820(Npc* s, Vec3f* p)
{
    Vec3f& a = s->aim;
    a = *p;
    s->aimYaw = Atan2(a.x - s->pos.x, a.z - s->pos.z);
    s->turn = WrapPi(s->aimYaw - s->yaw);
    s->aimDistSq = LenSq(*p - s->pos);
}
