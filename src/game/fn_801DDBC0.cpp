#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
int fn_801F8B64(char* g);
void fn_801F9E80(char* t, char* p, float f1, float f2, int i, int h, int g, int e, float f3, int d, int c, int b, int a);
void fn_801F9F00(char* t, float f1, float f2, float f3, int i, float f4, int h, int g, int e, float f5, int d, int c, int b, int a);
}
// Creates a timed effect from the owner's block target (+0x584) with twelve flags / integers and floats from the channel; with an entry (stop = 1) it targets that entry.
extern "C" void Mover__InitNavigate(char* o, int ch)
{
    int a = ts_PopInt(o, ch) != 0;
    int b = ts_PopInt(o, ch) != 0;
    int c = ts_PopInt(o, ch) != 0;
    int d = ts_PopInt(o, ch) != 0;
    float f27 = ts_PopFloat(o, ch);
    int e = ts_PopInt(o, ch) != 0;
    int g = ts_PopInt(o, ch);
    int h = ts_PopInt(o, ch);
    int i = ts_PopInt(o, ch);
    float j = ts_PopFloat(o, ch);
    float k = ts_PopFloat(o, ch);
    float l = ts_PopFloat(o, ch);
    float m = ts_PopFloat(o, ch);
    char* p = ts_PopActor(o, ch, 1);
    char* G = PORT_F(char*, o, 0xc8);
    fn_801F8B64(G);
    if (p) fn_801F9E80(PORT_F(char*, G, 0x584), p, k, j, i, h, g, e, f27, d, c, b, a);
    else fn_801F9F00(PORT_F(char*, G, 0x584), m, l, k, i, j, h, g, e, f27, d, c, b, a);
}
