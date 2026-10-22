#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_8023B958(char* g, char* name, unsigned char* out);
int fn_802A0CE8(char* g, int b, S32* i2, float f1, float f2, float f3, float f4, float f5, float f6, int flag);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Creates a timed object from eight channel values (six floats, a flag and an integer) for the named entry of the owner's block and stores the handle in the channel.
extern "C" void fn_801D8050(char* o, int ch)
{
    int own;
    unsigned char b;
    int flag = 1;
    float a = fn_802AB6B8(o, ch);
    float bb = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    float d = fn_802AB6B8(o, ch);
    if (fn_802AB650(o, ch) == 0) flag = 0;
    float e = fn_802AB6B8(o, ch);
    float f = fn_802AB6B8(o, ch);
    int i2 = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    char* g = PORT_F(char*, o, 0xc8);
    fn_8023B958(g, name, &b);
    int h = fn_802A0CE8(g, b, &i2, f, e, d, c, bb, a, flag);
    fn_802AB564(o, ch, h);
    if (own && name) fn_801BBA44(name);
}
