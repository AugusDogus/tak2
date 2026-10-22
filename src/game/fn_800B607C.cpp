// ppcdiff-run: --sane PPC_POKE=a1+0x874=0
// ppcdiff-run: --sane PPC_POKE=a1+0x874=1,a1+0xa80=0
// ppcdiff-run: --sane PPC_POKE=a1+0x874=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x874=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8035BB20[];              // bone name
extern char lbl_8035BB28[];              // projectile name
extern char lbl_8035BE84[];              // effect name
void fn_800D2EEC(char*, const char*, Vec3f*, Vec3f*);   // in a3=3 a4=3   launch a projectile
int fn_8023B99C(char*, const char*);     // bone index
void fn_8023BE98(Vec3f*, char*, int);    // out a1=3   node position
void fn_80287308(void* p);
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
}
// Drops what the creature (s) carries (+0x874): the carried thing is launched from the hand bone with the local
// velocity (1, 5, -0.5) turned by the creature's matrix (+0x40), its slot's timer (+0xa78 -> +8) is set to "never",
// a puff is spawned at the creature and the tether (+0xa80) released.
extern "C" void fn_800B607C(char* s)
{
    if (F(S32, s, 0x874) == 0) return;
    PORT_TEMP0(Vec3f, hand);
    fn_8023BE98(&hand, s, fn_8023B99C(s, lbl_8035BB20));
    F32* m = (F32*)(s + 0x40);
    float vy = 5.0f, vz = -0.5f;
    Vec3f v;
    v.x = vz * m[6] + (vy * m[3] + m[0]);
    v.y = vz * m[7] + (vy * m[4] + m[1]);
    v.z = vz * m[8] + (vy * m[5] + m[2]);
    fn_800D2EEC(s, lbl_8035BB28, &hand, &v);
    F(F32, F(GP(char), s, 0xa78), 8) = 3.38999991291338e+38f;
    fn_8028D774(lbl_8035BE84, (Vec3f*)(s + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (F(GP(void), s, 0xa80) != 0) fn_80287308(F(GP(void), s, 0xa80));
    F(S32, s, 0x874) = 0;
}
