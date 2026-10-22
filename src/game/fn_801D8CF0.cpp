#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_80251C44(char* g, char* name, F32* v);
void fn_801BBA44(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
// Reads a vector (z first) and a name from the channel and passes both with the owner's block to fn_80251C44.
extern "C" void fn_801D8CF0(char* o, int ch)
{
    int own;
    V3 P;
    V3* pp = &P;
    pp->z = fn_802AB6B8(o, ch);
    pp->y = fn_802AB6B8(o, ch);
    P.x = fn_802AB6B8(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    fn_80251C44(PORT_F(char*, o, 0xc8), name, &P.x);
    if (own && name) fn_801BBA44(name);
}
