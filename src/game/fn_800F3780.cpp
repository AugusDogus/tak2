#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x4ac=0x92000000 PPC_RET=fn_80293088=0x92100000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x4ac=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
void fn_80252418(char*);                        // stop the sound
void fn_801CA6EC(void*, int, void*, void*, void*);   // send a message
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3   spawn an effect
extern char lbl_803D5340[];                     // message dispatcher
extern const char lbl_8035EB94[];               // "Zipline_Planet"
extern const F32 lbl_8035EBA4[];              // 0.5
}
struct Motion { char pad[0xa0]; VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void SetTurn(float); };
// Equivalent (92.5%): the 0.5 literal and the ride speed get swapped float registers.
// Zipline arrival: records the target (+0x62c), sets both blend weights to 0.5, the speed (+0x4dc) from the ride
// speed (+0x6b8, also set as the motion's turn twice), the rest rotation (+0x6e0) from the current one, stops the
// sound, sends message 0x20012 with the vehicle and spawns the Zipline_Planet effect (+0x704) at the position.
extern "C" void fn_800F3780(char* o, char* target)
{
    F(GP(char), o, 0x62c) = target;
    F(F32, o, 0x688) = lbl_8035EBA4[0];
    F(F32, o, 0x68c) = lbl_8035EBA4[0];
    F(S32, o, 0x654) = 1;
    F(S32, o, 0x690) = 0;
    F(F32, o, 0x4dc) = F(F32, o, 0x6b8);
    ((Motion*)(o + 0x40c))->SetTurn(F(F32, o, 0x6b8));
    ((Motion*)(o + 0x40c))->SetTurn(F(F32, o, 0x6b8));
    Mtx33& dst = F(Mtx33, o, 0x6e0);
    Mtx33& src = F(Mtx33, o, 0x40);
    dst.m[0] = src.m[0]; dst.m[1] = src.m[1]; dst.m[2] = src.m[2];
    dst.m[3] = src.m[3]; dst.m[4] = src.m[4]; dst.m[5] = src.m[5];
    dst.m[6] = src.m[6]; dst.m[7] = src.m[7]; dst.m[8] = src.m[8];
    fn_80252418(o);
    F(S32, o, 0x67c) = 0;
    fn_801CA6EC(lbl_803D5340, 0x20012, 0, o, 0);
    F(GP(void), o, 0x704) = fn_80293088(lbl_8035EB94, &F(Vec3f, o, 0x34), 0, 0, 0, 0, 0, 0, -1);
}
