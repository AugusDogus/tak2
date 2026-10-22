// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
extern char* lbl_80405778;
char* fn_80274F60(int id, const char* name, void* h, int z);
char* fn_801CBB68(void* self, char* tbl, const char* name);
int fn_80190C20(const char* a, const char* b);   // strcmp
}
struct Link { GP(char) head; char pad[0x10]; GP(Link) next; };
#define NEXT(n) ((n) ? PORT_F(char*, n, 0x14) : PORT_F(char*, lbl_80405778, 0x14))
// Look up the entry called `name` in this object's table, then in its children's tables, and finally (when deep is set) among the global objects.
extern "C" char* fn_801CBA50(char* o, const char* name, const char* kind, int deep)
{
    char* t = fn_80274F60(0x60, kind, PORT_F(char*, o, 0x10), 0);
    if (t) {
        char* r = fn_801CBB68(o, t, name);
        if (r) return r;
    }
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = fn_80274F60(0x60, kind, PORT_F(char*, c, 0xc), 0);
        if (t) {
            char* r = fn_801CBB68(o, t, name);
            if (r) return r;
        }
    }
    if (deep) {
        char* n = 0;
        while ((n = NEXT(n)) != 0) {
            if (fn_80190C20(name, PORT_F(char*, PORT_F(char*, PORT_F(char*, n, 0), 0x80), 0x94) + 0x20) == 0) return PORT_F(char*, PORT_F(char*, n, 0), 0x80);
        }
    }
    return 0;
}
