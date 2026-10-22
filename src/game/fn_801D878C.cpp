#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_8023D5E4(char* g, int blk, int v, char* name);
void fn_801BBA44(void* p);   // operator delete[]
}
// Passes the channel value and the name argument to fn_8023D5E4 together with the owner's data block.
extern "C" void fn_801D878C(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int v = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    fn_8023D5E4(g, PORT_F(S32, g, 0x80), v, name);
    if (own && name) fn_801BBA44(name);
}
