#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_8026BE50(const char* a, const char* b);
// Finds the slot (32 from +8) whose name matches.
extern "C" char* PathManager__FindGroup(char* o, const char* name)
{
    char* p = o + 8;
    for (int i = 0; i < 32; i++) {
        char* s = PORT_F(char*, p, 0);
        if (s) {
            if (!fn_8026BE50(name, PORT_F(char*, s, 0))) return PORT_F(char*, p, 0);
        }
        p += 4;
    }
    return 0;
}
