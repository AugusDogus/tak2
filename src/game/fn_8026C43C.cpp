#include "port/types.h"
#include "game/vtab.h"
// Finds the slot (value at +4) that has an item with the given id.
extern "C" int fn_8026C43C(char* o, int id)
{
    if (id) {
        char* base = o + 8;
        int off = 0;
        for (int i = 0; i < 32; i++) {
            char* s = PORT_F(char*, base, i * 4);
            if (s) {
                char* n = PORT_F(char*, s, 0xc);
                if (n) do {
                    if (id == PORT_F(S32, n, 0)) return PORT_F(S32, PORT_F(char*, base, off), 4);
                    n = PORT_F(char*, n, 4);
                } while (n);
            }
            off += 4;
        }
    }
    return 0;
}
