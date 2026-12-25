#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_80364770[];
extern F32 lbl_80364D38[], lbl_80364D3C[];
int CAvatar_StartAnimation(char*, int, int, int, int, int);   // start a move
void CActor_SetAnimScriptVarInt(char*, char*, int, int);
void fn_8010F2C8(char*, float, float, float, char*);
void fn_8010F7AC(char*, int);
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)

static inline int Both(char* d) {
    int r = 0;
    if (F(S32, d, 0x2824) && F(S32, d, 0x2850)) r = 1;
    return r;
}

// Landing step: unless both flags of the controller (+0xf0) are set, and only in body mode 10, either start move 0x300 and
// copy the controller's recovery values, or start move 0x5400 and face the body along the script's heading.
extern "C" void fn_80160C38(char* o) {
    if (Both(F(GP(char), o, 0xf0))) return;
    char* b = F(GP(char), o, 0);
    if (F(S32, F(GP(char), b, 0x5bf8), 0x1b8) != 10) return;
    if (F(S32, F(GP(char), o, 0xf0), 0x2824)) {
        CAvatar_StartAnimation(b, 0x300, 0, 0, 0, 1);
        char* q = F(GP(char), o, 0xf0) + 0x128;
        float v = F(F32, q, 0x4dc);
        F(F32, o, 0x1dc) = v;
        F(F32, o, 0x1e0) = v;
        F(F32, o, 0x1e4) = v;
        F(F32, o, 0x1f0) = F(F32, q, 0x4f0);
        CActor_SetAnimScriptVarInt(F(GP(char), o, 0), lbl_80364770, 1, 0);
    } else {
        CAvatar_StartAnimation(b, 0x5400, 0, 0, 0, 1);
        F(S32, o, 0x1f8) = 1;
        PORT_TEMP0(F32, h);
        char* s = F(GP(char), F(GP(char), o, 0), 0x3c4);
        VFN(void, (char*, F32*), s, 4, 0x10)(VTHIS(s, 4, 0x10), &h);
        char* p = F(GP(char), o, 0);
        fn_8010F2C8(p, lbl_80364D38[0], h, lbl_80364D3C[0], p + 0x34);
        fn_8010F7AC(F(GP(char), o, 0), 1);
    }
}
