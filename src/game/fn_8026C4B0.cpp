#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_8026BE50(const char* a, const char* b);
// Finds the first node (list head at +0xc of a slot) whose item name matches.
extern "C" char* fn_8026C4B0(char* o, const char* name)
{
    char* p = o + 8;
    for (int i = 0; i < 32; i++) {
        char* s = PORT_F(char*, p, 0);
        p += 4;
        if (s) {
            char* n = PORT_F(char*, s, 0xc);
            if (n) {
                if (!fn_8026BE50(name, PORT_F(char*, PORT_F(char*, n, 0), 4))) return n;
            }
        }
    }
    return 0;
}
