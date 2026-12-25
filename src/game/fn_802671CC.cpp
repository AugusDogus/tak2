#include "port/types.h"
#include "game/vtab.h"
extern "C" char* SoundGroup__NextReclaimCandidate(int a, char* n);
// Continues the search after n; 0 when n is null.
extern "C" char* fn_802671CC(int a, char* n)
{
    char* r;
    if (n) r = SoundGroup__NextReclaimCandidate(a, PORT_F(char*, n, 0x50));
    else r = 0;
    return r;
}
