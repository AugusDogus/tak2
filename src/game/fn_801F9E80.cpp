#include "port/types.h"
extern "C" {
void fn_801F9F00(void* t, int a, int b, int c, int d, int e, int f, int g, int h, float x0, float z0, float x, float y, float z);
void fn_801FCC98(void* t);
}
// Constructor: forwards the arguments with the owner's x/z to the base initialiser, stores the owner and refreshes.
extern "C" void fn_801F9E80(char* t, char* owner, int a, int b, int c, int d, int e, int f, int g, int h, float x, float y, float z)
{
    fn_801F9F00(t, a, b, c, d, e, f, g, h, PORT_F(F32, owner, 0x34), PORT_F(F32, owner, 0x3c), x, y, z);
    PORT_F(char*, t, 8) = owner;
    fn_801FCC98(t);
}
