#include "port/types.h"
#include "game/vtab.h"
// Registers the object in the 32-bucket table (8 bytes per bucket, first slot at +4) by its kind byte, chaining at +0xc4, then recurses into the two children (+0xc8, +0xcc).
extern "C" void fn_80283FE4(char* o, char* t)
{
    unsigned k = PORT_F(unsigned char, PORT_F(char*, o, 0xd8), 0xc8);
    if (k <= 0x1f) {
        char* b = (char*)(k << 3);
        b += (long)t;   // (long): 32-bit on the console, pointer-sized on the host (was (int): truncated the host pointer)
        char* h = PORT_F(char*, b, 4);
        if (!h) {
            PORT_F(char*, b, 4) = o;
        } else {
            char* n;
            do {
                n = PORT_F(char*, h, 0xc4);
                if (!n) {
                    PORT_F(char*, h, 0xc4) = o;
                    break;
                }
                h = n;
            } while (h);
        }
    }
    char* c = PORT_F(char*, o, 0xc8);
    if (c) fn_80283FE4(c, t);
    char* d = PORT_F(char*, o, 0xcc);
    if (d) fn_80283FE4(d, t);
}
