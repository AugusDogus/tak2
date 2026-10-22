#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8027FF44(void* e);
// Runs fn_8027FF44 on every entry object.
extern "C" void fn_80280830(char* o)
{
    int i = 0;
    if (i < PORT_F(S32, o, 4)) {
        int off = 0;
        do {
            char* e = (char*)off;
            e += (int)PORT_F(char*, o, 0xc);
            i++;
            fn_8027FF44(PORT_F(char*, e, 0x78));
            off += 0xb0;
        } while (i < PORT_F(S32, o, 4));
    }
}
