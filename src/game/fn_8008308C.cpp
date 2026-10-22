#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { S32 pad0; GP(Ent) next; char pad8[0xa8 - 8]; F32 fade; F32 pad; F32 life; };
// Keep at most 90 live entries: when over, expire the one with the least time left (owns its literals).
extern "C" void fn_8008308C(char* o)
{
    float best = 10000.0f;
    Ent* bp = 0;
    int n = 0;
    for (Ent* c = F(Ent*, o, 0x1c); c; ) {
        Ent* e = c;
        c = c->next;
        float t = e->life;
        if (!(t <= 0.0f)) {
            n++;
            if (!(t >= best)) {
                best = t;
                bp = e;
            }
        }
    }
    if (n > 0x5a && bp) {
        bp->life = 0.0f;
        bp->fade = -1.0f;
    }
}
