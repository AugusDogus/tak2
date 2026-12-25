#include "port/types.h"
extern "C" void fn_80230BC0(void* e, int a, int b);
// Calls fn_80230BC0 for every slot whose mask matches the object's flags.
extern "C" void TerrainQuadtree__QueryRect(char* o, int a, int b)
{
    for (int i = 0; i < PORT_F(S32, o, 0x104); i++) {
        char* s = o + 8 + i * 8;
        if (PORT_F(S32, PORT_F(char*, o, 0), 0) & PORT_F(S32, s, -4)) fn_80230BC0(PORT_F(char*, s, 0), a, b);
    }
}
