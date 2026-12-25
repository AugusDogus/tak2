#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_802AB650(void* o, int ch);
}
struct Sub0 { char d[0x1c]; F32 val; char e[0x80]; VS8(a) VS3(b) virtual void Select(int v); };   // slot 11
struct Gb { char d[0x40c]; Sub0 s[1]; };
// Selects the channel value in the owner's sub-object (+0x40c) and sets its value (+0x1c) to the channel float.
extern "C" void fn_801DC21C(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    int v = fn_802AB650(o, ch);
    Gb* g = PORT_F(Gb*, o, 0xc8);
    Sub0* s = &g->s[0];
    g->s[0].Select(v);
    s->val = f;
}
