#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_803D5340[];                   // message dispatcher
extern char lbl_80364F64[], lbl_803541F0[];   // effect name, sound name
extern F32 lbl_80364F70[], lbl_80364F74[], lbl_80364F78[], lbl_80364F7C[];
void fn_80294BF0(char*);                      // release effect
void fn_801CA6EC(char*, int, int, char*, char*);   // post event
void fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
void fn_801C0BD0(char*, char*, char*, float, float);   // play sound on object
void fn_801CA8D4(char*, int, void*, char*);   // post message  // in a3=9
}
// Blast message 0xb0015 (as in fn_80015738): ids, position, inner radius, radius, power, flag.
struct BlastMsg { S32 a, b; F32 x, y, z; F32 half, radius, power; S32 on; };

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
    fn_8028D774(lbl_80364F64, o + 0x1a8, 0, 0, 0, 0, lbl_80364F70[0], lbl_80364F74[0], lbl_80364F74[0], lbl_80364F74[0], 0, -1, 0, 0);
    fn_801C0BD0(lbl_803541F0, F(GP(char), o, 0x154), 0, lbl_80364F78[0], lbl_80364F70[0]);
    PORT_TEMP0(BlastMsg, m);
    m.a = 0;
    m.b = -1;
    char* p = F(GP(char), o, 0x154);
    m.x = F(F32, p, 0x34); m.y = F(F32, p, 0x38); m.z = F(F32, p, 0x3c);
    m.half = lbl_80364F74[0];
    m.radius = lbl_80364F7C[0];
    m.power = lbl_80364F74[0];
    m.on = 0;
    fn_801CA8D4(lbl_803D5340, 0xb0015, &m, p);
}
