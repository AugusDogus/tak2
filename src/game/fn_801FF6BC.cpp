#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8037D168[];
extern F32 lbl_8037D178[];
void* fn_801BB8D8(unsigned n);   // operator new
char* fn_8026E740(void* mem, const char* s, Vec3f* p, int a, int b);
}
struct Ch { char d[0x14]; virtual void Free(int flags); };   // vptr at +0x14, slot 0
// Replaces the child at +0xc by a new object built from the position and two ids; remembers the position and sets the constant at +0x1c.
extern "C" void fn_801FF6BC(char* o, Vec3f* p, int a, int b)
{
    Ch* old = PORT_F(Ch*, o, 0xc);
    if (old) old->Free(3);
    char* n = fn_8026E740(fn_801BB8D8(0x78), lbl_8037D168, p, a, b);
    PORT_F(char*, o, 4) = n;
    float k = lbl_8037D178[0];
    PORT_F(char*, o, 0xc) = n;
    PORT_F(Vec3f, o, 0x44) = *p;
    PORT_F(F32, o, 0x1c) = k;
}
