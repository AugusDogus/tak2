// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x81000074=7,0x81000078=0x40000000,0x8200001c=0x40
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=0,0x81000074=5,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8200001c=0x10
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x81000074=7,0x81000078=0x40000000,0x8200001c=0x10
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x81000074=7,0x81000078=0x40000000,0x8200001c=0x20
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x81000074=7,0x81000078=0x40000000,0x8200001c=0x30
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x81000074=7,0x81000078=0x40000000,0x8200001c=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x81000074=7,0x81000078=0x40000000,0x8200002c=0x81000100
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000070=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x81000074=7,0x81000078=0x40000000,0x82000030=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x81000070=0
// ppcdiff-run: PPC_ARGS=a1=1
#include "port/types.h"
extern "C" {
extern char lbl_8037FE18[], lbl_80344EA0[];
extern S32 lbl_80406FD8;
}
// Destructor: restores the table; when it owns the pending value (+0x70) publishes it to the owner's slot selected by the mode mask; frees the object when bit 0 of the flags is set.
extern "C" void fn_80237B44(char* o, int flags)
{
    PORT_F(char*, o, 0x10) = lbl_8037FE18;
    if (PORT_F(S32, o, 0x70)) {
        char* q = PORT_F(char*, o, 0x18);
        int v = PORT_F(S32, o, 0x74);
        float f = PORT_F(F32, o, 0x78);
        if (PORT_F(S32, q, 0x30)) {
            if ((int)o == PORT_F(S32, q, 0x2c)) {
                unsigned m = lbl_80406FD8 & PORT_F(S32, q, 0x1c);
                PORT_F(S32, q, 0x2c) = v;
                switch (m) {
                case 0x10: PORT_F(F32, q, 0x24) = f; break;
                case 0x20: PORT_F(F32, q, 0x20) = f; break;
                case 0x30: PORT_F(F32, q, 0x28) = f; break;
                }
            }
        }
    }
    PORT_F(char*, o, 0x10) = lbl_80344EA0;
    if (flags & 1) delete o;
}
