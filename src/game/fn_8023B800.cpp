#include "port/types.h"
extern "C" {
int AnimationTable__GetById(int v, int);
void Instance__StartAnimation(void* o, void* p, int h, int a, int b, int c, int d);
}
// Resolves the handle of the owner's entry (+0x168) and forwards.
extern "C" int fn_8023B800(char* o, int x, int a, int b, int c, int d)
{
    char* p = PORT_F(char*, o, 0x80);
    int h = AnimationTable__GetById(PORT_F(S32, p, 0x168), x);
    Instance__StartAnimation(o, p, h, a, b, c, d);
}
