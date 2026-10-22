#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801D5FBC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_801F8B64(char* g);
void fn_801F9E80(char* t, char* p, float f1, float f2, int i, int h, int g, int e, float f3, int d, int c, int b, int a);
void fn_801F9F00(char* t, float f1, float f2, float f3, int i, float f4, int h, int g, int e, float f5, int d, int c, int b, int a);
}
// Creates a timed effect from the owner's block target (+0x584) with twelve flags / integers and floats from the channel; with an entry (stop = 1) it targets that entry.
extern "C" void fn_801DDBC0(char* o, int ch)
{
    int a = fn_802AB650(o, ch) != 0;
    int b = fn_802AB650(o, ch) != 0;
    int c = fn_802AB650(o, ch) != 0;
    int d = fn_802AB650(o, ch) != 0;
    float f27 = fn_802AB6B8(o, ch);
    int e = fn_802AB650(o, ch) != 0;
    int g = fn_802AB650(o, ch);
    int h = fn_802AB650(o, ch);
    int i = fn_802AB650(o, ch);
    float j = fn_802AB6B8(o, ch);
    float k = fn_802AB6B8(o, ch);
    float l = fn_802AB6B8(o, ch);
    float m = fn_802AB6B8(o, ch);
    char* p = fn_801D5FBC(o, ch, 1);
    char* G = PORT_F(char*, o, 0xc8);
    fn_801F8B64(G);
    if (p) fn_801F9E80(PORT_F(char*, G, 0x584), p, k, j, i, h, g, e, f27, d, c, b, a);
    else fn_801F9F00(PORT_F(char*, G, 0x584), m, l, k, i, j, h, g, e, f27, d, c, b, a);
}
