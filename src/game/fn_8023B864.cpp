#include "port/types.h"
extern "C" {
int AnimationTable__GetById(int v, int i);   // r4 = i (PORT proto_asm 2026-10-06)
void fn_8026F8BC(void* p, int n);
}
// Re-registers entry n only when entry n holds the owner's handle (or the first argument is negative).
extern "C" void fn_8023B864(char* o, int i, int n)
{
    if (i >= 0) {
        char* q = PORT_F(GP(char), o, 0x80);
        char* e = q + (n * 0x14 + 0x108);
        int h = AnimationTable__GetById(PORT_F(S32, q, 0x168), i);
        if (PORT_F(S32, e, 0xc) != h) return;
    }
    fn_8026F8BC(PORT_F(GP(char), o, 0x80), n);
}
