// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_8026865C(void*, int);
int fn_80267DC0(void*, int);
int fn_8026837C(void*);
char* fn_802640DC(int);
void fn_80267AF0(void* self, int now) {
    fn_8026865C(self, now);
    if (PORT_F(S32, self, 0x20) != 1) {
        PORT_F(S32, self, 0x24) = 0;
    } else {
        fn_80267DC0(self, now);
        void* vt = PORT_F(GP(void), self, 0x54);
        PORT_FNAT(int, (void*), vt, 0x64)((char*)self + PORT_F(S16, vt, 0x60));
        PORT_F(S32, self, 0x24) = now + PORT_F(S32, fn_802640DC(fn_8026837C(self)), 0x1C);
    }
}
}
