#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80269408(void* l, void* o);
char* fn_8026942C(void* l, void* o, void* n);
int fn_802685A8(void* n);
char* fn_80268490(void* n);
int fn_80190C20(const char* a, const char* b);   // strcmp
}
// Finds the entry of the object with the given name that is not hidden.
extern "C" char* fn_802646F8(char* o, const char* name)
{
    char* n = fn_80269408(PORT_F(char*, o, 0x24), o);
    if (n) do {
        if (!fn_802685A8(n)) {
            if (!fn_80190C20(fn_80268490(n), name)) return n;
        }
        n = fn_8026942C(PORT_F(char*, o, 0x24), o, n);
    } while (n);
    return 0;
}
