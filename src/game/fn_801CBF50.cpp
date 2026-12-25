#include "port/types.h"
#include "game/array.h"
extern "C" {
int strlen(const char* s);   // strlen
char* dblFindSection(int id, int kind, void* h, int z);
int fn_801CC150(void* self, char* tbl, const char* name, int n, Array<GP(char)>* arr);
}
// Collect into arr every entry whose name starts with `name` (kind 0x201 tables of this object and its children). Returns the count.
extern "C" int fn_801CBF50(char* o, Array<GP(char)>* arr, const char* name, int kind)
{
    int n = strlen(name);
    int count = 0;
    char* t = dblFindSection(0x201, kind, PORT_F(char*, o, 0x10), 0);
    if (t) count = fn_801CC150(o, t, name, n, arr);
    for (char* c = PORT_F(char*, o, 0x114); c; c = PORT_F(char*, c, 4)) {
        t = dblFindSection(0x201, kind, PORT_F(char*, c, 0xc), 0);
        if (t) count += fn_801CC150(o, t, name, n, arr);
    }
    return count;
}
