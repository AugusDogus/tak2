// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x1b0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=1 PPC_POKE=0x920001b0=2,0x920001a4=0x92100000,0x921001a0=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=1 PPC_POKE=0x920001b0=2,0x920001a4=0x92100000,0x921001a0=0
// ppcdiff-run: PPC_ARGS=a3=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_8011B814(void*, int, int);
void fn_8011B8B0(void*, int);
void fn_8011C6E4(char*);
}
// Checkpoint sync of the player's reaction component (s): saving stores the 29 12-byte channel records (+0x24),
// the record at +0x198 and the state words into buf (a looping current reaction, flag 2 of its definition, is
// paused around the copy); loading restores them with the current reaction cleared (+0x1b0 = 0, +0x1e0 = 1,
// +0x1c8/+0x1cc = 0). The component is then refreshed.
extern "C" void fn_8011C704(char* s, char* buf, int save)
{
    int i;
    if (save != 0) {
        S32 cur = F(S32, s, 0x1b0);
        bool paused = false;
        if (cur != 0 && (F(U32, F(GP(char), s, 0x1a4), cur * 0xd0) & 2)) {
            paused = true;
            fn_8011B8B0(s, 0);
        }
        for (i = 0; i < 0x1d * 3; i++) F(U32, buf, 0x1c + i * 4) = F(U32, s, 0x24 + i * 4);
        for (i = 0; i < 3; i++) F(U32, buf, 0x190 + i * 4) = F(U32, s, 0x198 + i * 4);
        F(U32, buf, 0) = F(U32, s, 0x1b0);
        F(U32, buf, 4) = F(U32, s, 0x1b8);
        F(U32, buf, 8) = F(U32, s, 0x1c0);
        F(U32, buf, 0xc) = F(U32, s, 0x1c4);
        F(U32, buf, 0x19c) = F(U32, s, 0x1b4);
        F(U32, buf, 0x1a0) = F(U32, s, 0x1bc);
        F(U32, buf, 0x1a4) = F(U32, s, 0x1c8);
        F(U32, buf, 0x1a8) = F(U32, s, 0x1cc);
        F(U32, buf, 0x1ac) = F(U32, s, 0x1e0);
        F(U32, buf, 0x1b0) = F(U32, s, 0x210);
        F(U32, buf, 0x1b4) = F(U32, s, 0x214);
        if (paused) fn_8011B814(s, cur, 0);
    } else {
        for (i = 0; i < 0x1d * 3; i++) F(U32, s, 0x24 + i * 4) = F(U32, buf, 0x1c + i * 4);
        for (i = 0; i < 3; i++) F(U32, s, 0x198 + i * 4) = F(U32, buf, 0x190 + i * 4);
        F(U32, s, 0x1b8) = F(U32, buf, 4);
        F(U32, s, 0x1c0) = F(U32, buf, 8);
        F(U32, s, 0x1c4) = F(U32, buf, 0xc);
        F(U32, s, 0x1bc) = F(U32, buf, 0x1a0);
        F(S32, s, 0x1e0) = 1;
        F(S32, s, 0x1c8) = 0;
        F(S32, s, 0x1cc) = 0;
        F(U32, s, 0x210) = F(U32, buf, 0x1b0);
        U32 w = F(U32, buf, 0x1b4);
        F(S32, s, 0x1b0) = 0;
        F(U32, s, 0x214) = w;
    }
    fn_8011C6E4(s);
}
