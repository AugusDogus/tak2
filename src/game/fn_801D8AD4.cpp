// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
char* fn_8027606C(char* blk);   // r3 = the block at +0x80 just loaded for the test (protoscan 2026-10-07)
int fn_802B8654(int v);
void fn_802B7464(char* p);
}
// Sets the float (+0x2c) of the entry's data block object (created on first use).
extern "C" void fn_801D8AD4(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    float v = fn_802AB6B8(o, ch);
    char* blk0 = PORT_F(GP(char), e, 0x80);
    if (PORT_F(S32, blk0, 0x90) == 0) {
        char* t = fn_8027606C(blk0);
        char* blk = PORT_F(GP(char), e, 0x80);
        PORT_F(S32, blk, 0x90) = fn_802B8654(PORT_F(S32, t, 0x64));
    }
    char* ob = PORT_F(char*, PORT_F(GP(char), e, 0x80), 0x90);
    PORT_F(F32, ob, 0x2c) = v;
    fn_802B7464(ob);
}
