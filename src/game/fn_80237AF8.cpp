#include "port/types.h"
// Advances the sequence number of the owner (+0) when it equals the cached one; clears the cache.
extern "C" void CollideStack__ReleaseMarker(char* o)
{
    char* q = PORT_F(char*, o, 0);
    if (q) {
        int t = PORT_F(S32, o, 0xc);
        if (t) {
            if (t == PORT_F(S32, q, 0x18)) {
                int v = (t & 0x7fffffff) + 1;
                PORT_F(S32, q, 0x18) = v;
                if (v < 0) PORT_F(S32, q, 0x18) = 0;
            }
        }
    }
    PORT_F(S32, o, 0xc) = 0;
}
