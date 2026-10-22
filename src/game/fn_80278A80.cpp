#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80190D44(const char* a, const char* b);   // strcmp
// Finds the entry (pointer table at +0x14) whose name (+0x74) equals the argument.
extern "C" char* fn_80278A80(char* o, const char* name)
{
    for (unsigned i = 0; i < PORT_F(U32, o, 0); i++) {
        char* e = PORT_F(GP(char)*, o, 0x14)[i];
        if (e && name) {
            if (!fn_80190D44(e + 0x74, name)) return e;
        }
    }
    return 0;
}
