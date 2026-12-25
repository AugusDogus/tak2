#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_803D61F4[];
void fn_8028734C(void* n);
}
// Runs fn_8028734C on every node with the given id (list linked by +4).
extern "C" void Attacher__FreeAllForOwner(int id)
{
    char* n = lbl_803D61F4[0];
    while (n) {
        char* c = n;
        n = PORT_F(char*, n, 4);
        if (PORT_F(S32, c, 8) == id) fn_8028734C(c);
    }
}
