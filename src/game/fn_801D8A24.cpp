// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
char* fn_8027606C(char* blk);   // r3 = the block at +0x80 just loaded for the test (protoscan 2026-10-07)
int fn_802B8654(int v);
void fn_802B7464(char* p);
}
// As fn_801D8984 on the entry of the channel.
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92000000 PPC_POKE=0x92000080=0x92100000,0x92100090=0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92000000 PPC_POKE=0x92000080=0x92100000,0x92100090=0x92200000
extern "C" void fn_801D8A24(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    if (PORT_F(S32, PORT_F(GP(char), e, 0x80), 0x90) == 0) {
        char* t = fn_8027606C(PORT_F(GP(char), e, 0x80));
        char* blk = PORT_F(GP(char), e, 0x80);
        PORT_F(S32, blk, 0x90) = fn_802B8654(PORT_F(S32, t, 0x64));
    }
    char* ob = PORT_F(GP(char), PORT_F(GP(char), e, 0x80), 0x90);
    PORT_F(F32, ob, 0x24) = b;
    fn_802B7464(ob);
    char* t1 = PORT_F(GP(char), PORT_F(GP(char), e, 0x80), 0x90); ob = t1;
    PORT_F(F32, ob, 0x28) = a;
    fn_802B7464(ob);
}
