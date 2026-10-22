// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_VZERO=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_VZERO=1 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100038=0xc2c80000,0x9200057c=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100038=0xc2c80000,0x9210005c=0x3f800000,0x921002a0=0x92200000,0x92200008=0x3f800000,0x9200057c=1,0x92000008=0x92300000,0x92300004=0xc2c80000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100038=0xc2c80000,0x9210005c=0xbf800000,0x921002a0=0x92200000,0x92200004=0x3f800000,0x9200057c=0,0x92000008=0x92300000,0x92300000=0xc2c80000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100038=0xc2c80000,0x9210005c=0xbf800000,0x921002a0=0x92200000,0x92200004=0x3f800000,0x9200057c=0,0x92000008=0x92300000,0x92300000=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100038=0x42c80000,0x9210005c=0x3f800000,0x921002a0=0x92200000,0x92200008=0x3f800000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
// "Can dive" test of the swim state (s; owner at +0, config at +8). In water (probe +0x3cc): refused when the
// owner (height +0x38, vertical speed +0x5c scaled by the owner's +0x2a0 up / down factor) is about to leave the
// surface (probe +0x3d0), or when the water is shallower than the config depth (+4 while diving, +0x57c, else
// +0); a ceiling (probe +0x3c8) above the surface gives 1, otherwise the dive flag +0x57c is returned. Out of
// water the dive flag is returned while the ceiling is less than 20 above the owner, else 0.
extern "C" S32 fn_8014DFB4(char* s)
{
    PORT_TEMP0(S32, inWater);
    F(GP(Probe), F(GP(char), s, 0), 0x3cc)->Get(&inWater);
    if (inWater != 0) {
        PORT_TEMP0(F32, surf);
        F(GP(Probe), F(GP(char), s, 0), 0x3d0)->Get(&surf);
        char* own = F(GP(char), s, 0);
        float vy = F(F32, own, 0x5c);
        float k;
        if (!OLe(vy, 0.0f)) k = F(F32, F(GP(char), own, 0x2a0), 8);
        else k = F(F32, F(GP(char), own, 0x2a0), 4);
        own = F(GP(char), s, 0);
        if (OGt(F(F32, own, 0x38) + vy * k, surf)) return 0;
        PORT_TEMP0(F32, floor);
        F(GP(Probe), own, 0x3c4)->Get(&floor);
        float depth = surf - floor;
        float lim;
        if (F(S32, s, 0x57c) != 0) lim = F(F32, F(GP(char), s, 8), 4);
        else lim = F(F32, F(GP(char), s, 8), 0);
        if (OLt(depth, lim)) return 0;
        PORT_TEMP0(F32, ceil);
        F(GP(Probe), F(GP(char), s, 0), 0x3c8)->Get(&ceil);
        if (!OLe(ceil, surf)) return 1;
        return F(S32, s, 0x57c);
    }
    PORT_TEMP0(F32, ceil);
    F(GP(Probe), F(GP(char), s, 0), 0x3c8)->Get(&ceil);
    if (OLt(ceil, F(F32, F(GP(char), s, 0), 0x38) + 20.0f)) return F(S32, s, 0x57c);
    return 0;
}
