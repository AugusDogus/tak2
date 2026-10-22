#include "port/types.h"
#include "game/vtab.h"
struct B { char a[0xb0]; char name[16]; };
struct E { char a[0xd8]; GP(B) d8; char b[4]; };
struct O { U16 n; char a[0xe]; GP(E) p10; };
extern "C" int fn_80190EDC(const char* a, const char* b, int n);
extern "C" int fn_802AF10C(O* o, GP(E)* out, const char* name)
{
    if (o) {
        int i = 0;
        for (*out = o->p10; i < o->n; *out = (E*)((char*)*out + 0xe0), i++) {
            if (fn_80190EDC(name, (*out)->d8->name, 16) == 0) return 1;
        }
    }
    *out = 0;
    return 0;
}
