#include "port/types.h"
extern "C" {
char* dblFindSection(int id, int kind, void* h, int z);
char* NamedPoint__FindInArrayByName(void* self, char* tbl, const char* name);
}
// Look up the entry called `name` in this object's kind-0x201 table, then in its children's; 0 when absent.
extern "C" char* NamedPoint__FindByName(char* o, const char* name, int kind)
{
    char* t = dblFindSection(0x201, kind, PORT_F(char*, o, 0x10), 0);
    if (t) {
        char* r = NamedPoint__FindInArrayByName(o, t, name);
        if (r) return r;
    }
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = dblFindSection(0x201, kind, PORT_F(char*, c, 0xc), 0);
        if (t) {
            char* r = NamedPoint__FindInArrayByName(o, t, name);
            if (r) return r;
        }
    }
    return 0;
}
