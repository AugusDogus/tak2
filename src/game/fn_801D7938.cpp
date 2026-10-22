#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_80293088(char* name, int f, int e, int d, int c, int b, int a, int z, int w);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Creates the object named by the channel argument from six integer channel values and stores its handle in the channel.
extern "C" void fn_801D7938(char* o, int ch)
{
    int own;
    int a = fn_802AB650(o, ch) != 0;
    int b = fn_802AB650(o, ch);
    int c = fn_802AB650(o, ch) != 0;
    int d = fn_802AB650(o, ch);
    int e = fn_802AB650(o, ch);
    int f = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    int h = fn_80293088(name, f, e, d, c, b, a, 0, -1);
    fn_802AB564(o, ch, h);
    if (own && name) fn_801BBA44(name);
}
