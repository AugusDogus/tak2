#include "port/types.h"
extern "C" {
char* dblGetItem(void* tbl, unsigned i);
int strcasecmp(const char* a, const char* b);   // strcmp
}
// Find the entry of table tbl (count at +0) whose name (at entry->+0x94 + 0x20) equals name; 0 when there is none.
extern "C" char* Instance__FindInArrayByName(void* self, char* tbl, const char* name)
{
    for (unsigned i = 0; i < PORT_F(U16, tbl, 0); i++) {
        char* e = dblGetItem(tbl, i);
        if (strcasecmp(name, PORT_F(char*, e, 0x94) + 0x20) == 0) return e;
    }
    return 0;
}
