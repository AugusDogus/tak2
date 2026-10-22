#include "port/types.h"
extern "C" {
char* fn_80274F60(int id, int kind, void* h, int z);
char* fn_801CC0D4(void* self, char* tbl, const char* name);
}
// Look up the entry called `name` in this object's kind-0x201 table, then in its children's; 0 when absent.
extern "C" char* fn_801CC020(char* o, const char* name, int kind)
{
    char* t = fn_80274F60(0x201, kind, PORT_F(char*, o, 0x10), 0);
    if (t) {
        char* r = fn_801CC0D4(o, t, name);
        if (r) return r;
    }
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = fn_80274F60(0x201, kind, PORT_F(char*, c, 0xc), 0);
        if (t) {
            char* r = fn_801CC0D4(o, t, name);
            if (r) return r;
        }
    }
    return 0;
}
