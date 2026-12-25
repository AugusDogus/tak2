#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB650(void* o, int ch);
char* fn_8027606C(void*);
int fn_802B8654(int v);
void fn_802B7464(char* p);
}
// Sets the two floats (+0x24, +0x28) of the sub-object (+0x90) of the object in the channel, creating it on first use.
// ppcdiff-run: PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000090=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000090=0x92100000
extern "C" void fn_801DE760(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    char* h = fn_802AB650(o, ch);
    if (PORT_F(S32, h, 0x90) == 0) {
        char* t = fn_8027606C(h);
        PORT_F(S32, h, 0x90) = fn_802B8654(PORT_F(S32, t, 0x64));
    }
    char* ob = PORT_F(GP(char), h, 0x90);
    PORT_F(F32, ob, 0x24) = b;
    fn_802B7464(ob);
    char* t1 = PORT_F(GP(char), h, 0x90); ob = t1;
    PORT_F(F32, ob, 0x28) = a;
    fn_802B7464(ob);
}
