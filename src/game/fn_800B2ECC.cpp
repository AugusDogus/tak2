// ppcdiff-run: --sane PPC_POKE=a1+0x250=0,a1+0xa1c=1
// ppcdiff-run: --sane PPC_POKE=a1+0x250=0,a1+0xa1c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0xa1c=0,a1+0x928=1,a1+0xa7c=0,a1+0x85c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0xa1c=0,a1+0x928=5,a1+0x85c=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0xa1c=1,a1+0x928=6,a1+0xa88=0x42c80000,a1+0x38=0,0x804050C8=0x40000000 PPC_RETSEQ=fn_800D8010=5,fn_800DA568=2
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0xa1c=1,a1+0x928=6,a1+0xa88=0x42c80000,a1+0x38=0,0x804050C8=0x40000000 PPC_RETSEQ=fn_800D8010=2,fn_800DA568=2
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0xa1c=1,a1+0x928=6,a1+0xa88=0x42c80000,a1+0x38=0,0x804050C8=0x40000000,a1+0xa7c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0xa1c=1,a1+0x928=0,a1+0x58c=0x3f800000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_804050C8;                 // fall distance that counts as "fell off"
void fn_800933A8(char*);                 // base update
void fn_800B65C8(char*, int);            // set state
void fn_800B6840(char* p);
void fn_800B68E0(char*);
void fn_800B83D0(char*);
void fn_800D0D1C(char*);
void fn_800D0D48(char*);
int fn_800D8010(char*, int);
void fn_800D804C(char* g);               // group update
int fn_800DA568(char*, int, int);
void fn_8023AF58(void*, float);          // fade out over a time
}
// Per-frame update of the creature (s): base update; while inactive (+0x250 clear) only fn_800D0D1C runs (if
// +0xa1c). Otherwise: fn_800D0D48 for an unbound (+0xa1c clear), living (state not 5 / 6) creature, its group
// (+0xa7c) is updated, damage above 0.5 (+0x58c) kills it (state 5). A creature (state not 0) that fell more than
// lbl_804050C8 below its home (+0xa84) is put back there and killed while its group still has more members (kind
// 2) than deaths, else it just disappears. Finally the brain steps (+0x85c clear) and the state machine run.
extern "C" void fn_800B2ECC(char* s)
{
    fn_800933A8(s);
    if (F(S32, s, 0x250) == 0) {
        if (F(S32, s, 0xa1c) != 0) fn_800D0D1C(s);
        return;
    }
    if (F(S32, s, 0xa1c) == 0 && F(S32, s, 0x928) != 5 && F(S32, s, 0x928) != 6) fn_800D0D48(s);
    if (F(GP(char), s, 0xa7c) != 0) fn_800D804C(F(GP(char), s, 0xa7c));
    if (!(F(F32, s, 0x58c) <= 0.5f)) fn_800B65C8(s, 5);
    if (F(S32, s, 0x928) != 0) {
        Vec3f* home = &F(Vec3f, s, 0xa84);
        Vec3f* pos = &F(Vec3f, s, 0x34);
        if (!(home->y - pos->y <= lbl_804050C8)) {
        if (F(GP(char), s, 0xa7c) != 0) {
            S32 n = fn_800D8010(F(GP(char), s, 0xa7c), 2);
            S32 left = n - fn_800DA568(F(GP(char), s, 0xa7c), 5, 2);
            if (left > 0) {
                *pos = *home;
                fn_800B65C8(s, 5);
            } else {
                fn_8023AF58(s, 0.0f);
            }
        } else {
            fn_8023AF58(s, 0.0f);
        }
    }
    }
    if (F(S32, s, 0x85c) == 0) {
        fn_800B83D0(s);
        fn_800B6840(s);
    }
    fn_800B68E0(s);
}
