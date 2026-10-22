#include "port/types.h"
extern "C" {
int fn_800739CC(void*, const char*, S32*);
void fn_80190DEC(char*, const char*);
}
struct Names { char pad[0x10]; U32 n; char pad14[0x28 - 0x14]; GP(char) cur; char pad2c[0xac - 0x2c]; char name[1][0x40]; };
// Select (adding it if new) a name in the table.
extern "C" void fn_80073958(Names* t, const char* s)
{
    int idx;
    if (!fn_800739CC(t, s, &idx)) {
        fn_80190DEC(t->name[idx], s);
        t->n++;
    }
    t->cur = t->name[idx];
}
