#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_801FCC98(char* t);
}
// Stores the entry (stop = 1) in slot n of the owner's target (+0x584, table at +0x3c) and refreshes it.
extern "C" void fn_801DDDB8(char* o, int ch)
{
    int n = fn_802AB650(o, ch);
    char* e = fn_801D5FBC(o, ch, 1);
    char* t = PORT_F(char*, PORT_F(char*, o, 0xc8), 0x584);
    if (t) {
        GP(char)* tab = (GP(char)*)(t + 0x3c);
        tab[n] = e;
        fn_801FCC98(t);
    }
}
