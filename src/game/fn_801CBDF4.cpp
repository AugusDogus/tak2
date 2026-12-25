#include "port/types.h"
#include "game/array.h"
extern "C" {
char* dblGetItem(void* tbl, unsigned i);
int strncasecmp(const char* a, const char* b, int n);   // strncmp
}
// Add every entry of table tbl whose name starts with name (n characters) to arr; returns how many were added.
extern "C" int fn_801CBDF4(void* self, Array<GP(char)>* arr, char* tbl, const char* name, int n)
{
    int count = 0;
    for (unsigned i = 0; i < PORT_F(U16, tbl, 0); i++) {
        char* e = dblGetItem(tbl, i);
        if (strncasecmp(name, PORT_F(char*, e, 0x94) + 0x20, n) == 0) {
            count++;
            char* te = e;
            arr->Add(te);
        }
    }
    return count;
}
