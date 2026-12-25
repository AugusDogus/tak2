#include "port/types.h"
#include "game/vtab.h"
// Stores the value at +0x40 of every entry object.
extern "C" void SecondaryModelSet__SetUpdateMode(char* o, int v)
{
    int i = 0;
    if (i < PORT_F(S32, o, 4)) {
        int off = 0;
        do {
            char* e = (char*)off;
            e += (int)PORT_F(char*, o, 0xc);
            i++;
            off += 0xb0;
            PORT_F(S32, PORT_F(char*, e, 0x78), 0x40) = v;
        } while (i < PORT_F(S32, o, 4));
    }
}
