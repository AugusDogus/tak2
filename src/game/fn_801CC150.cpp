#include "port/types.h"
#include "game/array.h"
extern "C" {
char* fn_80275B34(void* tbl, unsigned i);
int fn_80190EDC(const char* a, const char* b, int n);   // strncmp
}
// Add every entry of table tbl whose name (at +0xc) starts with name (n characters) to arr; returns how many were added.
extern "C" int fn_801CC150(void* self, char* tbl, const char* name, int n, Array<GP(char)>* arr)
{
    int count = 0;
    for (unsigned i = 0; i < PORT_F(U16, tbl, 0); i++) {
        char* e = fn_80275B34(tbl, i);
        if (fn_80190EDC(name, e + 0xc, n) == 0) {
            count++;
            char* te = e;
            arr->Add(te);
        }
    }
    return count;
}
