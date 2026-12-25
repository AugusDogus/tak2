#include "port/types.h"
extern "C" unsigned ActorList__GetCount(void* n);
// Returns the entry of the list at +0x3c with the shortest chain (0 when empty).
extern "C" char* ProtagonistGroup__FindSmallestSubgroup(char* o)
{
    char* best = PORT_F(char*, o, 0x3c);
    char* r = 0;
    if (best) {
        unsigned cnt = ActorList__GetCount(best);
        char* m = PORT_F(char*, best, 0x10);
        if (m) do {
            unsigned c = ActorList__GetCount(m);
            if (c < cnt) {
                cnt = c;
                best = m;
            }
            m = PORT_F(char*, m, 0x10);
        } while (m);
        r = best;
    }
    return r;
}
