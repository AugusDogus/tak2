#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
// Blast message 0xb0015 (as in fn_80015738): ids, position, inner radius, radius, power, flag.
struct BlastMsg {
    S32 a, b;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
    BlastMsg() { a = 0; b = -1; }
};
extern "C" {
extern char lbl_803D5340[];                   // message dispatcher
void fn_80294BF0(char*);                      // release effect
void fn_801CA6EC(char*, int, int, char*, char*);   // post event
int fn_8028D774(const char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
int fn_801C0BD0(const char*, char*, float, float, char*);   // play sound on object
void fn_801CA8D4(char*, int, BlastMsg*, char*);   // post message  // in a3=9
}

// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001a0=0x92100000,0x92000154=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920001a0=0,0x92000154=0x92200000
// Explode: release the held effect (+0x1a0), post event 0x2000d, spawn the explosion effect at +0x1a8, play the sound on
// the target (+0x154) and post a radius-3 blast at the target's position.
extern "C" void fn_80164F00(char* o) {
    if (F(GP(char), o, 0x1a0)) {
        fn_80294BF0(F(GP(char), o, 0x1a0));
        F(GP(char), o, 0x1a0) = 0;
    }
    char* t = F(GP(char), o, 0x154);
    fn_801CA6EC(lbl_803D5340, 0x2000d, 0, F(GP(char), o, 0), t ? t + 0x194 : 0);
    fn_8028D774("JujuFleaHit", o + 0x1a8, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    fn_801C0BD0("thwark_xpld", F(GP(char), o, 0x154), 0.75f, 0.0f, 0);
    BlastMsg m;
    m.a = 0;
    m.pos = F(Vec3f, F(GP(char), o, 0x154), 0x34);
    m.half = 1.0f;
    m.radius = 3.0f;
    m.power = 1.0f;
    m.on = 0;
    fn_801CA8D4(lbl_803D5340, 0xb0015, &m, F(GP(char), o, 0x154));
}
