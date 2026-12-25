#include "port/types.h"
extern "C" {
char* dblFindSection(int id, int kind, void* h, int z);
char* dblGetItem(void* tbl, unsigned i);
}
// Entry i of this object's kind-0x201 table; 0 when the table is missing or i is out of range.
extern "C" char* fn_801CC2A8(char* o, int i, int kind)
{
    char* t = dblFindSection(0x201, kind, PORT_F(char*, o, 0x10), 0);
    if (t && PORT_F(U16, t, 0) > i) return dblGetItem(t, i);
    return 0;
}
