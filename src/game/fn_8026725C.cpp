#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* SoundGroup__NextReclaimCandidate(int a, int b);
char* fn_802671CC(int a, void* n);
}
// Counts the nodes found by the search.
extern "C" int SoundGroup__CountReclaimCandidates(int a, int b)
{
    int c = 0;
    char* n = SoundGroup__NextReclaimCandidate(a, b);
    if (n) do {
        c++;
        n = fn_802671CC(a, n);
    } while (n);
    return c;
}
