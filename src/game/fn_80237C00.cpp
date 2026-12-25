// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8100005c=7,0x81000060=0x40000000,0x8200001c=0x40
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=0,0x8100005c=5,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8200001c=0x10
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8100005c=7,0x81000060=0x40000000,0x8200001c=0x10
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8100005c=7,0x81000060=0x40000000,0x8200001c=0x20
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8100005c=7,0x81000060=0x40000000,0x8200001c=0x30
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8100005c=7,0x81000060=0x40000000,0x8200001c=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8100005c=7,0x81000060=0x40000000,0x8200002c=0x81000100
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000058=1,0x81000018=0x82000000,0x82000030=1,0x8200002c=0x81000000,0x80406FD8=0x70,0x8100005c=7,0x81000060=0x40000000,0x82000030=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x81000058=0
// ppcdiff-run: PPC_ARGS=a1=1
#include "port/types.h"
extern "C" {
extern char lbl_8037FE00[], lbl_80344EA0[];
extern S32 lbl_80406FD8;
}
struct Ray {
    char pad[0x1c];
    U32 flags;
    F32 f20, f24, f28;
    S32 owner;
    // Set the end distance that belongs to the query type.
    void SetRange(float t) {
        switch (flags & lbl_80406FD8) {
        case 0x10: f24 = t; break;
        case 0x20: f20 = t; break;
        case 0x30: f28 = t; break;
        }
    }
};
// Destructor: restores the table; when it owns the pending value (+0x58) publishes it to the owner's slot selected by the mode mask; frees the object when bit 0 of the flags is set.
extern "C" void fn_80237C00(char* o, int flags)
{
    PORT_F(char*, o, 0x10) = lbl_8037FE00;
    if (PORT_F(S32, o, 0x58)) {
        char* q = PORT_F(char*, o, 0x18);
        int v = PORT_F(S32, o, 0x5c);
        float f = PORT_F(F32, o, 0x60);
        if (PORT_F(S32, q, 0x30)) {
            if ((int)o == PORT_F(S32, q, 0x2c)) {
                ((Ray*)q)->owner = v;
                ((Ray*)q)->SetRange(f);
            }
        }
    }
    PORT_F(char*, o, 0x10) = lbl_80344EA0;
    if (flags & 1) delete o;
}
