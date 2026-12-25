#include "port/types.h"
struct E { S32 a; S32 b; };
extern "C" void CActor__SelectModelSlot(char* unused, char* p, int n)
{
    int off = n * 8;
    char* t1 = p + 0x1ac;
    int v = *(S32*)(t1 + off);
    if (v) {
        unsigned short f = PORT_F(U16, p, 2);
        PORT_F(S32, p, 0x78) = v;
        PORT_F(U16, p, 2) = f | 4;
    } else {
        unsigned short f = PORT_F(U16, p, 2);
        char* t0 = p + 0x1a8;
        int w = *(S32*)(t0 + off);
        PORT_F(S32, p, 0x78) = w;
        PORT_F(U16, p, 2) = f & 0xfffb;
    }
}
