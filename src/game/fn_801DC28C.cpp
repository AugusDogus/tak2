#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
}
struct Sub0 { char d[0x1c]; F32 val; char e[0x80]; VS8(a) VS3(b) virtual void Select(int v); };   // slot 11
struct Gb { char d[0x40c]; Sub0 s[1]; };
// As Floater__SetPathAndDistance on the entry of the channel.
extern "C" void Floater__SetPathAndDistanceActor(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    int v = ts_PopInt(o, ch);
    Gb* g = (Gb*)ts_PopActor(o, ch, 0);
    Sub0* s = &g->s[0];
    g->s[0].Select(v);
    s->val = f;
}
