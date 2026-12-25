#include "port/types.h"
#include "game/vtab.h"
extern "C" int strcasecmp(const char* a, const char* b);   // strcmp
// Finds the item named name in the lists of the slots selected by the mask.
extern "C" char* PathManager__FindPath(char* o, const char* name, int mask)
{
    char* p = o + 8;
    for (int i = 0; i < 32; i++) {
        char* s = PORT_F(char*, p, 0);
        p += 4;
        if (s && (mask & PORT_F(S32, s, 4))) {
            char* n = PORT_F(char*, s, 0xc);
            if (n) do {
                if (!strcasecmp(name, PORT_F(char*, PORT_F(char*, n, 0), 4))) return PORT_F(char*, n, 0);
                n = PORT_F(char*, n, 4);
            } while (n);
        }
    }
    return 0;
}
