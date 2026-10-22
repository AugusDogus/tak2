// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,a3=1 PPC_POKE=0x81000080=0x82000000,0x82000128=5,0x82000114=6 PPC_RET=fn_80281F08=5
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,a3=0 PPC_POKE=0x81000080=0x82000000,0x82000114=5 PPC_RET=fn_80281F08=5
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,a3=0 PPC_POKE=0x81000080=0x82000000,0x82000114=6 PPC_RET=fn_80281F08=5
// ppcdiff-run: PPC_ARGS=a2=-1
#include "port/types.h"
extern "C" {
int fn_80281F08(int v, int i);   // r4 = i (PORT proto_asm 2026-10-06)
void fn_8026F8BC(void* p, int n);
}
// Re-registers entry n only when entry n holds the owner's handle (or the first argument is negative).
extern "C" void fn_8023B864(char* o, int i, int n)
{
    if (i >= 0) {
        char* q = PORT_F(GP(char), o, 0x80);
        char* e = q + (n * 0x14 + 0x108);
        int h = fn_80281F08(PORT_F(S32, q, 0x168), i);
        if (PORT_F(S32, e, 0xc) != h) return;
    }
    fn_8026F8BC(PORT_F(GP(char), o, 0x80), n);
}
