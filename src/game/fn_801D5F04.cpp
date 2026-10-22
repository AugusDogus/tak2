#include "port/types.h"
extern "C" {
void fn_802AB564(void* o, int ch, int v);
void fn_802A5998(void* o, int ch, int v);
void fn_802A5A0C(void* o, int ch, int v);
int fn_802AB650(void* o, int ch);
}
// As fn_801D5E08 with a single value b; returns the channel result and, when c is set and the result is valid, records it.
extern "C" int fn_801D5F04(char* o, int a, int b, int c)
{
    char* s = PORT_F(char*, o, 0xfc);
    int f10 = PORT_F(S32, s, 0x10);
    int f0c = PORT_F(S32, s, 0xc);
    fn_802AB564(o, 3, b);
    fn_802A5998(o, 3, a);
    fn_802A5A0C(o, 3, 1);
    PORT_F(S32, PORT_F(char*, o, 0xfc), 0xc) = f0c;
    PORT_F(S32, PORT_F(char*, o, 0xfc), 0x10) = f10;
    int r = fn_802AB650(o, 3);
    if (c && r != -1) {
        PORT_F(S8, PORT_F(char*, o, 0xfc), 8) = -1;
        PORT_F(S8, PORT_F(char*, o, 0xfc), 9) = -1;
        fn_802A5998(o, 3, r);
    }
    return r;
}
