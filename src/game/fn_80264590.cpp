#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80264A80(void* o, void* p);
void fn_8026A5CC(void* p, int v);
}
// Releases the entry when the registration fails.
extern "C" void fn_80264590(char* o, char* p)
{
    if (p) {
        if (!fn_80264A80(o, p)) fn_8026A5CC(p, 3);
    }
}
