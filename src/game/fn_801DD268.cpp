#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
void fn_801F820C(char* g, float f, int w, S32* a, S32* b);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to 0, 1 or 2 from the two results fn_801F820C reports for the channel integer / float.
extern "C" void fn_801DD268(char* o, int ch)
{
    int a;
    int b;
    int w = fn_802AB650(o, ch);
    float f = fn_802AB6B8(o, ch);
    fn_801F820C(PORT_F(char*, o, 0xc8), f, w, &a, &b);
    int r = 0;
    if (b) {
        r = 1;
        if (a) r = 2;
    }
    fn_802AB564(o, ch, r);
}
