#include "port/types.h"
extern "C" int fn_80190D44(const char*, const char*);
struct Names { char pad[0x10]; U32 n; char pad14[0xac - 0x14]; char name[1][0x40]; };
// Look a name up in the table; *idx = its slot (or the first free one); 1 if found.
extern "C" int fn_800739CC(Names* t, const char* s, U32* idx)
{
    int found = 0;
    unsigned i = 0;
    char* e = t->name[0];
    for (; i < t->n; e += 0x40, i++)
        if (fn_80190D44(s, e) == 0) {
            found = 1;
            break;
        }
    *idx = i;
    return found;
}
