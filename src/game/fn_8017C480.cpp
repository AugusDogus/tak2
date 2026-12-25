#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern F32 lbl_803661D0[];
extern GP(char) gWorld;               // game globals
extern F32 lbl_803D5278[];                    // frame time
int CAvatar_StartAnimation(char*, int, int, int, int, int);   // start a move
void fn_80066AC8(char*, int);
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

// Move *p toward z by d without overshooting.
static inline void Approach(F32* p, float z, float d) {
    float v = *p;
    if (v > z) {
        v = v - d;
        *p = v;
        if (v < z) *p = z;
    } else if (v < z) {
        v = v + d;
        *p = v;
        if (v > z) *p = z;
    }
}

// Countdown of the body (+0x6370): when it runs out, clear the stun (vtable +0x30, entry 0x60), notify the game
// (fn_80066AC8) and start move 0x6700.
extern "C" void fn_8017C480(char* o) {
    int t1 = 0; if (F(F32, F(GP(char), o, t1), 0x6370) > 0.0f) {
        Approach(&F(F32, F(GP(char), o, 0), 0x6370), 0.0f, lbl_803D5278[0]);
        char* b = F(GP(char), o, 0);
        if (F(F32, b, 0x6370) == lbl_803661D0[0]) {
            VFN(void, (char*, int), b, 0x30, 0x60)(VTHIS(b, 0x30, 0x60), 0);
            fn_80066AC8(gWorld, 1);
            CAvatar_StartAnimation(F(GP(char), o, 0), 0x6700, 1, 1, 0, 1);
        }
    }
}
