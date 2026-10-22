#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x41c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x41c=1,a1+0x410=0,a1+0x480=0xffffffff,a1+0x418=1,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=2,0x920003e4=2,0x920003dc=0x92200000,0x920003e0=0x92300000 PPC_RETSEQ=fn_800AC8D4=1/0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x41c=1,a1+0x410=0,a1+0x480=1,a1+0x418=1,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=2,0x920003e4=2,0x920003dc=0x92200000,0x920003e0=0x92300000 PPC_RET=fn_800AC8D4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x41c=1,a1+0x410=0,a1+0x480=1,a1+0x418=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=2,0x920003e4=2,0x920003dc=0x92200000,0x920003e0=0x92300000 PPC_RET=fn_800AC8D4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x41c=1,a1+0x410=1,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=2,0x920003e4=1,0x920003dc=0x92200000
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x41c=1,a1+0x410=0,a1+0x480=0,a1+0x418=1,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x920003e4=1,0x920003dc=0x92200000 PPC_RET=fn_800AC8D4=1
// ppcdiff-plain: off the player table of the game globals is random
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404F64;
void fn_800AC764(char*, char*);          // a player steps on
void fn_800AC7F0(char* p, char* pl);     // the player leaves
int fn_800AC8D4(char* a, char* b);       // player on the pad?
void fn_8020973C(void* o);
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Body { VS8(a) VS6(b) virtual char* Shape(); };   // slot 14
// Per-frame update of a pressure pad (s, only while active, +0x250): refreshes its top point (+0x42c: position
// with y raised by the shape's +0x14 minus +8) and its trigger point (+0x438: position with y raised by +0x444),
// then, when armed (+0x41c) and not locked (+0x410), lets each player step on (first one wins, index kept in
// +0x480) or, with +0x418 set, releases the pad when its player has left.
extern "C" void fn_800AC568(char* s)
{
    fn_8020973C(s);
    if (F(S32, s, 0x250) == 0) return;
    Vec3f* pos = &F(Vec3f, s, 0x34);
    Vec3f* top = &F(Vec3f, s, 0x42c);
    *top = *pos;
    float y = top->y;
    float hi = F(F32, ((Body*)(s + 0x190))->Shape(), 0x14);
    float lo = F(F32, ((Body*)(s + 0x190))->Shape(), 8);
    top->y = y + hi - lo;
    Vec3f* trig = &F(Vec3f, s, 0x438);
    *trig = *pos;
    trig->y = trig->y + F(F32, s, 0x444);
    if (F(S32, s, 0x41c) == 0) return;
    for (S32 i = 0; i < F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x10); i++) {
        char* pl = ((Globals*)lbl_80404F64)->Get(i);
        if (pl == 0) break;
        if (F(S32, s, 0x410) != 0) continue;
        if ((F(S32, s, 0x480) == -1 || F(S32, s, 0x480) == i) && fn_800AC8D4(s, pl) != 0) {
            fn_800AC764(s, pl);
            F(S32, s, 0x480) = i;
        } else if (F(S32, s, 0x418) != 0 && F(S32, s, 0x480) == i) {
            fn_800AC7F0(s, pl);
            F(S32, s, 0x480) = -1;
        }
    }
}
