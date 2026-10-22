#include "port/types.h"
extern "C" {
char* fn_80275B34(void* tbl, unsigned i);
int fn_80190C20(const char* a, const char* b);   // strcmp
}
// Find the entry of table tbl (count at +0) whose name at +0xc equals name; 0 when there is none.
extern "C" char* fn_801CC0D4(void* self, char* tbl, const char* name)
{
    for (unsigned i = 0; i < PORT_F(U16, tbl, 0); i++) {
        char* e = fn_80275B34(tbl, i);
        if (fn_80190C20(name, e + 0xc) == 0) return e;
    }
    return 0;
}
