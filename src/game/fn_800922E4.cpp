#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0xd9,0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x92100438=0x92200000,0x92100434=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0xb1,0x80404F64=0x92000000,0x920003e4=0,0x92100438=0x92200000,0x92100434=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92400000 PPC_POKE=a1+0x1fc=5,a1+0x798=1,0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x92100438=0x92200000,0x92202828=0x92400000,0x92100434=0x92300000,0x92300024=0x92400000
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=5,a1+0x798=0,0x80404F64=0x92000000,0x920003a0=0x92500000,0x92500004=0x25,0x920003e4=1,0x920003dc=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=5,a1+0x798=0,0x80404F64=0x92000000,0x920003a0=0x92500000,0x92500004=3,0x920003e4=1,0x920003dc=0x92100000
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0xda,0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92400000 PPC_POKE=a1+0x1fc=5,a1+0x798=1,0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000,0x92100438=0x92200000,0x92202828=0,0x92100434=0x92300000,0x92300024=0x92400000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x1fc=5,a1+0x798=1,0x80404F64=0x92000000,0x920003e4=1,0x920003dc=0x92100000
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
void fn_80252418(char*);                          // stop the sound
void fn_802E8418(int, void*, float, float);       // fade a light
void fn_8023AF58(char*);                          // default death animation
void fn_8013C2A4(char*, int);                     // select the charge level
void fn_80128EE8(char*);                          // drop the carried object
extern S32 lbl_8040594C;                          // light manager
extern GP(char) lbl_80404F64;                        // game globals
extern const F32 lbl_80355AA8[];                // 0
extern const F32 lbl_80355AAC[];                // 0.01
}
struct Pickup { char pad[0x30]; VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void Hide(int); };
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
// Pickup collected: kinds 0xd9, 0xda and 0xb1 are just hidden and silenced; a flagged pickup (+0x798) or any pickup
// in level 0x25 is hidden, silenced and its light (+0x3f4) faded out over 0.01 s with the respawn timer reset;
// otherwise the collect animation plays. The player's charge and carry components forget it if they held it.
// The middle test goes through an inline so that g++ does not fold the adjacent 0xd9 / 0xda tests into a range check.
static inline int Kind(char* o) { return F(S32, o, 0x1fc); }
extern "C" void fn_800922E4(char* o)
{
    if (F(S32, o, 0x1fc) == 0xd9 || Kind(o) == 0xda || F(S32, o, 0x1fc) == 0xb1) {
        ((Pickup*)o)->Hide(1);
        fn_80252418(o);
    } else if (F(S32, o, 0x798) != 0 || F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x25) {
        ((Pickup*)o)->Hide(1);
        fn_80252418(o);
        fn_802E8418(lbl_8040594C, F(GP(char), o, 0x3f4), lbl_80355AA8[0], lbl_80355AAC[0]);
        F(S32, o, 0x79c) = 0;
        F(F32, o, 0x7a4) = F(F32, o, 0x7a0);
    } else {
        fn_8023AF58(o);
    }
    char* comp = ((PGlobals*)lbl_80404F64)->Get(0) + 0x40c;
    if (F(GP(char), F(GP(char), comp, 0x2c), 0x2828) == o) {
        fn_8013C2A4(F(GP(char), comp, 0x2c), 0);
        fn_80252418(o);
    }
    if (F(GP(char), F(GP(char), comp, 0x28), 0x24) == o) fn_80128EE8(F(GP(char), comp, 0x28) + 8);
}
