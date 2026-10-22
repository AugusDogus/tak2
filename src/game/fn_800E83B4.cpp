// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=5,0x803C5E60=0xffffffff
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x40400000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x40800000
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x42c80000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x40800000
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x3f800000,a1+0x68=0,a1+0x6c=0
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x40400000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0x42c80000,0x803D5280=0x40800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5E5C[];                              // excluded type id
extern int lbl_80407084;                                   // contact result for excluded types
struct Timing { char pad[0x24]; F32 time; };
extern Timing lbl_803D525C;                                // frame timing (+0x24 time)
extern float lbl_803D5280[];                               // game time
extern const char lbl_8035D9A8[];                          // "cata_bump"
int fn_801B10B8(char*, char*, void*, void*);               // base contact handler
void fn_801C0C2C(const char*, char*, int, float, float);   // play a sound at a position
}
// Equivalent (92.7% native): the original addresses the timing struct through lis/addi + 0x24 (base pointer), which no
// declaration form reproduced for a single read; literal pool 0x8035DAC4-0x8035DAD8 is private.
// Catapult contact: excluded types return the fixed result; moving faster than 2 units/s with the last bump sound
// more than 2 seconds ago (+0x2b44) plays cata_bump at the position with a volume of speed^2 / 100 clamped to [0, 1];
// the bump time is then set and the base handler runs.
extern "C" int fn_800E83B4(char* o, char* other, void* a, void* b)
{
    if ((F(U32, other, 0) & lbl_803C5E5C[0].mask) == lbl_803C5E5C[0].value) return lbl_80407084;
    Vec3f* vel = &F(Vec3f, o, 0x64);
    float sq = (*vel * *vel).Ref().Sum();
    if (!OLe(sq, 4.0f)) {
        if (!OLe(lbl_803D525C.time, F(F32, o, 0x2b44) + 2.0f)) {
            float vol = 0.0f;
            char* pos = o + 0x34;
            float v = sq * 0.01f;
            float one = 1.0f;
            if (!OLt(v, vol)) {
                vol = v;
                if (!OLe(vol, one)) vol = one;
            }
            fn_801C0C2C(lbl_8035D9A8, pos, 0, vol, 0.0f);
        }
    }
    F(F32, o, 0x2b44) = lbl_803D5280[0];
    return fn_801B10B8(o, other, a, b);
}
