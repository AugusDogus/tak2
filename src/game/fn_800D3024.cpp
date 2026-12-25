// ppcdiff-run: --sane PPC_POKE=a1+0x894=0
// ppcdiff-run: --sane PPC_POKE=a1+0x894=0xffffffff
// ppcdiff-run: --sane PPC_POKE=a1+0x894=1
// ppcdiff-run: --sane PPC_POKE=a1+0x894=3 PPC_RETF=fn_801CDFCC=1.5
// ppcdiff-run: PPC_POKE=a1+0x894=2 PPC_FEWVALS=3
// ppcdiff-plain: off the carried count +0x894 is random
#include "port/types.h"
#include "math/vec.h"
struct Rot33 : Mtx33 {
    Rot33& operator=(const Rot33& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Creature {
    char p0[0x40];
    Rot33 rot;              // 0x40
    Vec3f vel;              // 0x64
    char p70[0x80 - 0x70];
    GP(char) model;         // 0x80
    char p84[0x894 - 0x84];
    S32 carried;            // 0x894
    char p898[4];
    GP(Creature) load[61];  // 0x89c, carried creatures
    GP(void) tether[61];    // 0x990, their tethers
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
int fn_8023B8C8(Creature*, int, int, int, int);   // play animation
void fn_80287308(void* p);
void fn_802B01AC(char*, float);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetYZ(Vec3f& v, float y, float z) { v.y = y; v.z = z; }
// Throws the last creature a carrier (s) holds (count +0x894, carried creatures +0x89c, their tethers +0x990):
// the tether is released and cleared, the creature plays animation 0x1600 with full blend, takes the carrier's
// orientation (+0x40) and is launched with the local velocity (random -3..3, 3, -2) turned into world space.
extern "C" void fn_800D3024(Creature* s)
{
    if (s->carried <= 0) return;
    s->carried--;
    fn_80287308(s->tether[s->carried]);
    s->tether[s->carried] = 0;
    Creature* c = s->load[s->carried];
    fn_8023B8C8(c, 0x1600, 1, 0, 0);
    fn_802B01AC(c->model + 0x108, 1.0f);
    c->rot = s->rot;
    Vec3f v, unused;   // retail reserves a second vector
    Zero(v);
    SetYZ(v, 3.0f, -2.0f);
    v.x = fn_801CDFCC(&lbl_80405F88, -3.0f, 3.0f);
    v = v * c->rot;
    c->vel = v;
}
