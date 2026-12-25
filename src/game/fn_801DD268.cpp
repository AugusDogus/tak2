#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
void fn_801F820C(char* g, float f, int w, S32* a, S32* b);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to 0, 1 or 2 from the two results fn_801F820C reports for the channel integer / float.
extern "C" void Mover__ReturnToPath(char* o, int ch)
{
    int a;
    int b;
    int w = ts_PopInt(o, ch);
    float f = ts_PopFloat(o, ch);
    fn_801F820C(PORT_F(char*, o, 0xc8), f, w, &a, &b);
    int r = 0;
    if (b) {
        r = 1;
        if (a) r = 2;
    }
    ts_PushInt(o, ch, r);
}
