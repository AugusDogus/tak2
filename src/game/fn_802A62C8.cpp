#include "port/types.h"
extern "C" int MemFree(void* p);
struct H { char pad[0x14]; U32 n; };
struct O { char pad[0x1c]; GP(H) h; char pad2[0x8]; GP(char) p28; GP(unsigned char) p2c; };
extern "C" void AnimScript__FreeStringVars(O* o) {
    unsigned n = o->h->n;
    if (n) {
        unsigned i = 0;
        if (i < n) {
            int off = 0;
            do {
                if (o->p2c[i] == 5) MemFree(*(GP(void)*)((char*)off + (int)o->p28));
                i++; off += 4;
            } while (i < o->h->n);
        }
    }
}
