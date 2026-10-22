#include "port/types.h"
extern "C" int fn_80073EAC(char*);
// Whether the actor kind (and, for kinds 0/3, its type 0x18/0x6a/0x98) is one that is respawned.
extern "C" int fn_800742D0(char* x)
{
    int k = fn_80073EAC(x);
    if (k == 5 || k == 2 || k == 4) return 1;
    if (k != 3) {
        if (k != 0) return 0;
    }
    switch (*(S32*)(x + 0x1fc)) {
    case 0x18:
    case 0x6a:
    case 0x98:
        return 1;
    }
    return 0;
}
