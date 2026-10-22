// ppcdiff-run: --sane PPC_RET=fn_8011A730=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_RET=fn_8011A730=1 PPC_RETF=fn_80182684=100000.0
// ppcdiff-run: --sane PPC_RET=fn_8011A730=0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=0xb,0x9200018c=0x92300000
// ppcdiff-run: --sane PPC_RET=fn_8011A730=0 PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=0xa,0x9200018c=0x92300000
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8011A730(char*);
void fn_8014E92C(char*);
void fn_801511F0(char* t, char* p);
float fn_80182684(char*, int);
}
struct Set { U32 w[13]; };               // 0x34 bytes of tuning values
struct State { GP(char) own; VS1(a) virtual void Apply(); };
static inline bool Enough(char* meter, float need) { return fn_80182684(meter, 0x14) >= need; }
// Per-frame update of a player state (s; owner at +0, state block at +0xf0): runs the block's step, then picks
// the tuning set for the current mode - the powered one (+0x1c4, block entry +0x38) while the meter (+0x5bf8) is
// active with at least the owner's +0x2ec of energy, the mode-0xb one (+0x1f8, entry +0x60) or the default
// (+0x190, entry +0x10) - copies it to the live set (+0x18c) and applies it (virtual 1).
extern "C" void fn_8014B2EC(char* s)
{
    fn_8014E92C(F(GP(char), s, 0xf0));
    if (fn_8011A730(F(GP(char), F(GP(char), s, 0), 0x5bf8)) != 0 && Enough(F(GP(char), F(GP(char), s, 0), 0x5bf8), F(F32, F(GP(char), s, 0), 0x2ec))) {
        char* b = F(GP(char), s, 0xf0);
        fn_801511F0(b + 8, b + 0x38);
        *F(GP(Set), s, 0x18c) = F(Set, s, 0x1c4);
    } else if (F(S32, F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x1b8) == 0xb) {
        char* b = F(GP(char), s, 0xf0);
        fn_801511F0(b + 8, b + 0x60);
        *F(GP(Set), s, 0x18c) = F(Set, s, 0x1f8);
    } else {
        char* b = F(GP(char), s, 0xf0) + 8;
        fn_801511F0(b, b + 8);
        *F(GP(Set), s, 0x18c) = F(Set, s, 0x190);
    }
    ((State*)s)->Apply();
}
