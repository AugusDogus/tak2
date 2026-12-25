#include "port/types.h"
#include "game/vtab.h"
struct E { char a[0xb0]; char name[16]; char b[9]; U8 b0c9; char c[0x26]; };
struct O { U16 n; char a[2]; GP(E) p; };
extern "C" {
int strlen(const char* s);
int strncasecmp(const char* a, const char* b, int n);
}
extern "C" int fn_802AF19C(O* o, unsigned char* out, const char* name)
{
    int i = 0;
    E* e = o->p;
    if (i < o->n) {
        do {
            char* nm = e->name;
            unsigned len = strlen(name);
            unsigned n2 = 16;
            if (len < n2) n2 = len;
            if (strncasecmp(name, nm, n2) == 0) {
                *out = e->b0c9;
                return 1;
            }
            i++;
            e++;
        } while (i < o->n);
    }
    *out = 0xff;
    return 0;
}
