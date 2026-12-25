#include "port/types.h"
extern "C" int fn_80268480(void* n);
struct N { char pad[0x50]; GP(N) nx; };
struct O { char pad[0x48]; GP(N) p48; };
extern "C" N* SoundGroup__NextVoiceForPlayer(O* o, int key, N* start) {
    N* n = start;
    if (n == 0) n = o->p48;
    else n = n->nx;
    while (n && key != 0) {
        if (key == fn_80268480(n)) break;
        n = n->nx;
    }
    return n;
}
