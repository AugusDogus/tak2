#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80264840(void* n);
int fn_80190C20(const char* a, const char* b);   // strcmp
}
// Finds the node (list at +0x1c8, linked by +0x38) whose name equals the argument.
extern "C" char* fn_8025D44C(char* o, const char* name)
{
    char* n = PORT_F(char*, o, 0x1c8);
    if (n) do {
        if (!fn_80190C20(fn_80264840(n), name)) return n;
        n = PORT_F(char*, n, 0x38);
    } while (n);
    return 0;
}
