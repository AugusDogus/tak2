#include "port/types.h"
extern "C" void fn_8023078C(void* e, int a, int b, int c);
// Calls fn_8023078C for every slot whose mask matches the object's flags.
extern "C" void TerrainQuadtree__QueryLine(char* o, int a, int b, int c)
{
    for (int i = 0; i < PORT_F(S32, o, 0x104); i++) {
        char* s = o + 8 + i * 8;
        if (PORT_F(S32, PORT_F(char*, o, 0), 0) & PORT_F(S32, s, -4)) fn_8023078C(PORT_F(char*, s, 0), a, b, c);
    }
}
