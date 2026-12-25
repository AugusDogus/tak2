// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_8027606C(char* blk);   // r3 = the block at +0x80 just loaded for the test (protoscan 2026-10-07)
int fn_802B8654(int v);
void fn_802B7464(char* p);
}
// Sets the two floats (+0x24, +0x28) of the owner's data block object, creating that object on first use.
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000c8=0x92100000,0x92100080=0x92200000,0x92200090=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000c8=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000
extern "C" void fn_801D8984(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    char* g = PORT_F(GP(char), o, 0xc8);
    if (PORT_F(S32, PORT_F(GP(char), g, 0x80), 0x90) == 0) {
        char* t = fn_8027606C(PORT_F(GP(char), g, 0x80));
        char* blk = PORT_F(GP(char), g, 0x80);
        PORT_F(S32, blk, 0x90) = fn_802B8654(PORT_F(S32, t, 0x64));
    }
    char* ob = PORT_F(GP(char), PORT_F(GP(char), g, 0x80), 0x90);
    PORT_F(F32, ob, 0x24) = b;
    fn_802B7464(ob);
    char* t1 = PORT_F(GP(char), PORT_F(GP(char), g, 0x80), 0x90); ob = t1;
    PORT_F(F32, ob, 0x28) = a;
    fn_802B7464(ob);
}
