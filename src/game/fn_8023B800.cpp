#include "port/types.h"
extern "C" {
int fn_80281F08(int v, int);
void fn_8026F798(void* o, void* p, int h, int a, int b, int c, int d);
}
// Resolves the handle of the owner's entry (+0x168) and forwards.
extern "C" void fn_8023B800(char* o, int x, int a, int b, int c, int d)
{
    char* p = PORT_F(char*, o, 0x80);
    int h = fn_80281F08(PORT_F(S32, p, 0x168), x);
    fn_8026F798(o, p, h, a, b, c, d);
}
