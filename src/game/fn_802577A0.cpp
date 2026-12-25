// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
extern char lbl_80381108[];
}
// Initialises the table object: -1 fill of 64 entries, capacity fields and flags.
extern "C" void SurfaceMap__Construct(void *self) {
    S32 *p;
    int i;
    PORT_F(GP(char), self, 0) = lbl_80381108;
    PORT_F(S32, self, 4) = 0;
    PORT_F(S32, self, 20) = -64;
    p = (S32*)((char*)self + 280);
    PORT_F(S32, self, 8) = -1;
    PORT_F(S32, self, 24) = 1;
    PORT_F(S32, self, 16) = -1;
    for (i = 0; i < 64; i++) {
        *p = -1;
        p--;
    }
}
