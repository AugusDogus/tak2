#include "port/types.h"
#include "game/vtab.h"
struct E { char a[2]; U16 n; char b[4]; GP(char) p; };
extern "C" int fn_8030C710(const char* a, const char* b, int n);
extern "C" char* fn_802B0370(char* name, E* e)
{
    if (e) {
        unsigned i = 0;
        char* q = 0;
        int off = 0;
        if (i < e->n) {
            do {
                if (fn_8030C710(name, e->p + off, 16) == 0) return e->p + off + 0x10;
                if (fn_8030C710(name, e->p + off + 0x10, 16) == 0) return e->p + off;
                i++;
                off += 0x20;
            } while (i < e->n);
        }
    }
    return name;
}
