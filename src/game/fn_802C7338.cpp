// ppcdiff-run: PPC_ARGS=a1=0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" GP(char) lbl_80405920;
static inline void ClearFlag(U8* flags, int f) { *flags &= ~f; }
// Unlinks the animator from the list of running ones.
extern "C" void fn_802C7338(char* self)
{
    char* vt = PORT_F(GP(char), self, 0x2c);
    if (PORT_FNAT(int, (void*), vt, 0xf4)(self + PORT_F(S16, vt, 0xf0)) != 0) {
        if (lbl_80405920 == self) {
            lbl_80405920 = PORT_F(GP(char), self, 0x1c);
        } else {
            for (char* p = lbl_80405920; PORT_F(GP(char), p, 0x1c) != 0; p = PORT_F(GP(char), p, 0x1c)) {
                if (PORT_F(GP(char), p, 0x1c) == self) {
                    PORT_F(GP(char), p, 0x1c) = PORT_F(GP(char), self, 0x1c);
                    break;
                }
            }
        }
        ClearFlag((U8*)(self + 0x10), 1);
    }
}
