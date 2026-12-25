// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x83000000,0x8100000c=0x81000100,0x83000004=0x84000000,0x8400000c=0x84000100,0x8400010c=0x84000200,0x8400020c=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x83000000,0x8100000c=0,0x83000004=0x84000000,0x8400000c=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0,0x8100000c=0x81000100
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x81000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_802CC4C4(void *arg0, void *arg1) {
    void *vt;
    void *t0;
    void *tC;
    void *tC2;
    void *t0b;

    if (arg1 != 0 && arg1 != arg0) {
        vt = PORT_F(GP(void), arg1, 0x10);
        PORT_FNAT(void, (void *), vt, 0x44)((char *)arg1 + PORT_F(S16, vt, 0x40));
        t0 = PORT_F(GP(void), arg0, 0);
        PORT_F(GP(void), arg1, 0) = t0;
        tC = PORT_F(GP(void), arg0, 0xC);
        PORT_F(GP(void), arg1, 8) = arg0;
        PORT_F(GP(void), arg1, 0xC) = tC;
        tC2 = PORT_F(GP(void), arg0, 0xC);
        if (tC2 != 0) {
            PORT_F(GP(void), tC2, 8) = arg1;
        }
        t0b = PORT_F(GP(void), arg0, 0);
        PORT_F(GP(void), arg0, 0xC) = arg1;
        if (t0b != 0 && PORT_F(GP(void), PORT_F(GP(void), t0b, 4), 0xC) != 0) {
            do {
                PORT_F(GP(void), PORT_F(GP(void), arg0, 0), 4) = PORT_F(GP(void), PORT_F(GP(void), PORT_F(GP(void), arg0, 0), 4), 0xC);
            } while (PORT_F(GP(void), PORT_F(GP(void), PORT_F(GP(void), arg0, 0), 4), 0xC) != 0);
        }
    }
}
}
