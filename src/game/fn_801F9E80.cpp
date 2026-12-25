#include "port/types.h"
extern "C" {
void fn_801F9F00(void* t, float x0, float z0, float x, int a, float y, int b, int c, int d, float z, int e, int f, int g, int h);
void Mover__CompactStateList(void* t);
}
// Constructor: forwards the arguments with the owner's x/z to the base initialiser, stores the owner and refreshes.
extern "C" void fn_801F9E80(char* t, char* owner, float x, float y, int a, int b, int c, int d, float z, int e, int f, int g, int h)
{
    fn_801F9F00(t, PORT_F(F32, owner, 0x34), PORT_F(F32, owner, 0x3c), x, a, y, b, c, d, z, e, f, g, h);
    PORT_F(char*, t, 8) = owner;
    Mover__CompactStateList(t);
}
