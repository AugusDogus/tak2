#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
void fn_8023D5E4(char* g, int blk, int v, char* name);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Passes the channel value and the name argument to fn_8023D5E4 together with the owner's data block.
extern "C" void Actor__LoadModelGeometry(char* o, int ch)
{
    int own;
    char* g = PORT_F(char*, o, 0xc8);
    int v = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    fn_8023D5E4(g, PORT_F(S32, g, 0x80), v, name);
    if (own && name) Heap_DeleteArray(name);
}
