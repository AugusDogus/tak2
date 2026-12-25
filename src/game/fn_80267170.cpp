#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802684C0(void* n);
int fn_80268A04(void* n);
}
// Finds the first node (from n, linked by +0x50) that is active and not blocked.
extern "C" char* SoundGroup__NextReclaimCandidate(int a, char* n)
{
    while (n) {
        if (fn_802684C0(n)) {
            if (!fn_80268A04(n)) break;
        }
        n = PORT_F(char*, n, 0x50);
    }
    return n;
}
