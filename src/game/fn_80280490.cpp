#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80279C30(void* e);
// Runs fn_80279C30 on the object (+0x78) of every entry (0xb0 bytes from +0xc; count at +4).
extern "C" void fn_80280490(char* o)
{
    int i = 0;
    if (i < PORT_F(S32, o, 4)) {
        int off = 0;
        do {
            char* e = (char*)off;
            e += (int)PORT_F(char*, o, 0xc);
            i++;
            fn_80279C30(PORT_F(char*, e, 0x78));
            off += 0xb0;
        } while (i < PORT_F(S32, o, 4));
    }
}
