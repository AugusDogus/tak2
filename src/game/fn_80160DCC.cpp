// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RETF=fn_802ABB10=0.0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100034=0,0x9210003c=0
// ppcdiff-run: --sane PPC_RETF=fn_802ABB10=0.0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100034=0x3f800000,0x9210003c=0
// ppcdiff-run: --sane PPC_RETF=fn_802ABB10=0.0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100034=0xbf800000,0x9210003c=0
// ppcdiff-run: --sane PPC_RETF=fn_802ABB10=2.0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100034=0xbf800000,0x9210003c=0x3f000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern char lbl_80364D40[], lbl_80364D50[], lbl_80364D60[];   // parameter names (x, y, z)
void fn_8011512C(char*, const char*, float, int);
void fn_801187FC(char*, int, int, int, int, int);
float fn_8018C24C(float, float);         // atan2f
float fn_802ABB10(char* blk, int w, char* name);   // script parameter
}
// Start of a scripted walk-to state (s; owner at +0, player state block at +0xf0): reads the target position from
// the three script parameters of the trigger (+0x220 -> +0x80) into +0x228..+0x230, saves the owner's +0x6374 in
// +0x224 and sets it to 2, publishes the parameters on the owner, starts move 0x400 and aims the state block
// (+0x27e4 = 0, +0x27e8 = 1, heading +0x27ec = direction to the target, +0x27f0 = 0.5).
extern "C" void fn_80160DCC(char* s)
{
    F(F32, s, 0x228) = fn_802ABB10(F(GP(char), F(GP(char), s, 0x220), 0x80), 3, lbl_80364D40);
    F(F32, s, 0x22c) = fn_802ABB10(F(GP(char), F(GP(char), s, 0x220), 0x80), 3, lbl_80364D50);
    F(F32, s, 0x230) = fn_802ABB10(F(GP(char), F(GP(char), s, 0x220), 0x80), 3, lbl_80364D60);
    char* own = F(GP(char), s, 0);
    F(S32, s, 0x21c) = 1;
    F(U32, s, 0x224) = F(U32, own, 0x6374);
    F(S32, own, 0x6374) = 2;
    fn_8011512C(F(GP(char), s, 0), lbl_80364D40, F(F32, s, 0x228), 0);
    fn_8011512C(F(GP(char), s, 0), lbl_80364D50, F(F32, s, 0x22c), 0);
    fn_8011512C(F(GP(char), s, 0), lbl_80364D60, F(F32, s, 0x230), 0);
    fn_801187FC(F(GP(char), s, 0), 0x400, 0, 0, 0, 1);
    own = F(GP(char), s, 0);
    float dx = F(F32, s, 0x228) - F(F32, own, 0x34);
    float dz = F(F32, s, 0x230) - F(F32, own, 0x3c);
    float yaw;
    if (dz == 0.0f) {
        if (dx == 0.0f) yaw = 0.0f;
        else if (!OLe(dx, 0.0f)) yaw = lbl_80406F68 * 0.5f;
        else yaw = -lbl_80406F68 * 0.5f;
    } else {
        yaw = fn_8018C24C(dx, dz);
    }
    char* b = F(GP(char), s, 0xf0);
    F(S32, b, 0x27e4) = 0;
    F(F32, b, 0x27e8) = 1.0f;
    F(F32, b, 0x27ec) = yaw;
    F(F32, b, 0x27f0) = 0.5f;
}
