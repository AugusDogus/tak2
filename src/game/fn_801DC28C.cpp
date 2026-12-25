#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
struct Sub0 { char d[0x1c]; F32 val; char e[0x80]; VS8(a) VS3(b) virtual void Select(int v); };   // slot 11
struct Gb { char d[0x40c]; Sub0 s[1]; };
// As fn_801DC21C on the entry of the channel.
extern "C" void fn_801DC28C(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    int v = fn_802AB650(o, ch);
    Gb* g = (Gb*)fn_801D5FBC(o, ch, 0);
    Sub0* s = &g->s[0];
    g->s[0].Select(v);
    s->val = f;
}
