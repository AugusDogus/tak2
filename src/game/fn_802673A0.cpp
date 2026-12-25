#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* SoundGroup__NextReclaimCandidate(int a, int b);
char* fn_802671CC(int a, void* n);
int VoiceReclaim__IsQuieter(int a, void* p, void* q);
}
// Picks the best node of the search by the comparison (and checks it against the limit c when given).
extern "C" char* VoiceReclaim__PickQuietest(int a, int x, int b, char* c)
{
    char* best = SoundGroup__NextReclaimCandidate(a, b);
    char* n = fn_802671CC(a, best);
    while (n) {
        if (VoiceReclaim__IsQuieter(a, n, best)) best = n;
        n = fn_802671CC(a, n);
    }
    if (!c || VoiceReclaim__IsQuieter(a, best, c)) return best;
    return 0;
}
