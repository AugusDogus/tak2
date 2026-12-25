#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_801FCC98(void* t);
}
// Fixed pointer table, embedded in the target at +0x3c.
struct Table { GP(char) d[4]; GP(char)& operator[](int i) { return d[i]; } };
struct Target { char pad[0x3c]; Table tab; };
// Stores the entry (stop = 1) in slot n of the owner's target (+0x584, table at +0x3c) and refreshes it.
extern "C" void fn_801DDDB8(char* o, int ch)
{
    int n = fn_802AB650(o, ch);
    char* e = fn_801D5FBC(o, ch, 1);
    Target* t = PORT_F(Target*, PORT_F(char*, o, 0xc8), 0x584);
    if (t) {
        t->tab[n] = e;
        fn_801FCC98(t);
    }
}
