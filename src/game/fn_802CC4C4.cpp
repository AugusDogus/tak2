// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void EzNode__InsertBefore(void *arg0, void *arg1) {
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
