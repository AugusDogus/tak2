#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void Mover__CompactStateList(void* t);
}
// Fixed pointer table, embedded in the target at +0x3c.
struct Table { GP(char) d[4]; GP(char)& operator[](int i) { return d[i]; } };
struct Target { char pad[0x3c]; Table tab; };
// Stores the entry (stop = 1) in slot n of the owner's target (+0x584, table at +0x3c) and refreshes it.
extern "C" void Mover__SetNavigateAuxIgnore(char* o, int ch)
{
    int n = ts_PopInt(o, ch);
    char* e = ts_PopActor(o, ch, 1);
    Target* t = PORT_F(Target*, PORT_F(char*, o, 0xc8), 0x584);
    if (t) {
        t->tab[n] = e;
        Mover__CompactStateList(t);
    }
}
