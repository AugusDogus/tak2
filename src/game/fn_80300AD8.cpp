// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=0 PPC_POKE=0x92000144=0x92100000,0x92200004=0x000000ff,0x92200008=0x02ff0300
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=1 PPC_POKE=0x92000144=0x92100000,0x92200004=0x00000001,0x92200008=0x02030400
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=2 PPC_POKE=0x92000144=0x92100000,0x92200004=0x00000001,0x92200008=0xff03ff00
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=3 PPC_POKE=0x92000144=0x92100000,0x92200004=0x000000ff,0x92200008=0xffffff00
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=3 PPC_POKE=0x92000144=0x92100000,0x92200004=0x00000007,0x92200008=0x08090a00 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=4 PPC_POKE=0x92000144=0x92100000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0xff,a3=0x92200000,a4=0 PPC_POKE=0x92000144=0x92100000,0x92200004=0x000000ff,0x92200008=0xffffff00
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern const U8 lbl_80407118[4];         // quadrant masks of the four corner slots
}
// Fill the corner-sharing table of quadrant q of quadtree node `node` (n) in a terrain patch (t; 31-byte nodes
// at +0x144, children at +3): for each of the four corners of the quadrant, the candidate cells are the node's
// own child slot and the matching children of its neighbours (+7..+0xa); the four resulting cell indices go to
// n + 0xb + q * 4 (0xff = none) and the number of existing ones to n + 0x1b + q.
extern "C" void fn_80300AD8(char* t, int node, char* n, int q)
{
    U8 a[4], b[4];
    int i;
    for (i = 0; i < 4; i++) { a[i] = 0xff; b[i] = 0xff; }
    switch (q) {
    case 0:
        a[2] = 0xff; a[3] = (U8)node; b[2] = F(U8, n, 9);
        b[0] = F(U8, n, 7); a[0] = 0xff; a[1] = (U8)node;
        break;
    case 1:
        a[2] = 0xff; a[3] = (U8)node; b[2] = F(U8, n, 9);
        b[1] = F(U8, n, 8); a[1] = 0xff; a[0] = (U8)node;
        break;
    case 2:
        a[3] = 0xff; a[2] = (U8)node; b[3] = F(U8, n, 0xa);
        b[0] = F(U8, n, 7); a[0] = 0xff; a[1] = (U8)node;
        break;
    case 3:
        a[3] = 0xff; a[2] = (U8)node; b[3] = F(U8, n, 0xa);
        b[1] = F(U8, n, 8); a[1] = 0xff; a[0] = (U8)node;
        break;
    default:
        break;
    }
    for (i = 0; i <= 3; i++) {
        U32 bi = b[i];
        if (bi != 0xff) a[i] = F(U8, F(GP(char), t, 0x144) + bi * 0x1f + 3, F(U8, n, 1) ^ lbl_80407118[i]);
    }
    F(U8, n, 0x1b + q) = 0;
    for (i = 0; i <= 3; i++) {
        U32 ai = a[i];
        if (ai != 0xff) {
            U32 c = F(U8, F(GP(char), t, 0x144) + ai * 0x1f + 3, lbl_80407118[i] ^ q);
            F(U8, n, 0xb + i + q * 4) = (U8)c;
            if (c != 0xff) F(U8, n, 0x1b + q) = (U8)(F(U8, n, 0x1b + q) + 1);
        } else {
            F(U8, n, 0xb + i + q * 4) = (U8)ai;
        }
    }
}
