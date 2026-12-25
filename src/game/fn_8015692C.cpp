#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern F32 lbl_803D5284[];                    // frame time
extern F32 lbl_80364458[], lbl_8036445C[];
extern char lbl_80364428[];
void CActor_SetAnimScriptVarInt(char*, char*, int, int);
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

// Track the body's height band (+0x3ec query, entry 0x10): the running average at +0x124 (weight +0x150) moves toward
// 0 while the band is low, else toward +0x148; then count down +0x128 and report its expiry.
extern "C" void fn_8015692C(char* o) {
    float dt = lbl_803D5284[0];
    PORT_TEMP0(F32, q[6]);
    char* s = F(GP(char), F(GP(char), o, 0), 0x3ec);
    VFN(void, (char*, F32*), s, 4, 0x10)(VTHIS(s, 4, 0x10), q);
    float x;
    if (q[2] - q[1] < lbl_80364458[0]) x = lbl_8036445C[0];
    else x = F(F32, o, 0x148);
    float n = F(F32, o, 0x150);
    float den = n + dt;
    float num = F(F32, o, 0x124) * n + x * dt;
    if (!IsZero(den, num)) F(F32, o, 0x124) = num / den;
    float t = F(F32, o, 0x128);
    float z = lbl_8036445C[0];
    if (t > z) {
        t = t - dt;
        F(F32, o, 0x128) = t;
        if (!(t > z)) {
            F(F32, o, 0x128) = z;
            CActor_SetAnimScriptVarInt(F(GP(char), o, 0), lbl_80364428, 0, 0);
        }
    }
}
