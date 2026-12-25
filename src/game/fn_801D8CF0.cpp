#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
int fn_80251C44(char* g, char* name, F32* v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
// Reads a vector (z first) and a name from the channel and passes both with the owner's block to fn_80251C44.
extern "C" void Protagonist__ScaleChildOBB(char* o, int ch)
{
    int own;
    V3 P;
    V3* pp = &P;
    pp->z = ts_PopFloat(o, ch);
    pp->y = ts_PopFloat(o, ch);
    P.x = ts_PopFloat(o, ch);
    char* name = ts_PopString(o, ch, &own);
    fn_80251C44(PORT_F(char*, o, 0xc8), name, &P.x);
    if (own && name) Heap_DeleteArray(name);
}
