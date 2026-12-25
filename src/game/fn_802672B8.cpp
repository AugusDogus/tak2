#include "port/types.h"
#include "game/vtab.h"
extern "C" char* SoundGroup__NextReclaimCandidate(int a, char* n);
// Walks from p (linked by +0x50): returns the first node equal to the search result, 0 when q comes first or the list ends.
extern "C" char* VoiceReclaim__PickFirst(int a, int x, char* p, char* q)
{
    char* first = SoundGroup__NextReclaimCandidate(a, p);
    char* n = p;
    if (n) do {
        if (n == q) return 0;
        if (n == first) return n;
        n = PORT_F(char*, n, 0x50);
    } while (n);
    return 0;
}
