#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8027FE8C(void* e, int a);
// Runs fn_8027FE8C with the argument on every entry object.
extern "C" void fn_80280674(char* o, int a)
{
    int i = 0;
    if (i < PORT_F(S32, o, 4)) {
        int off = 0;
        do {
            char* e = (char*)off;
            e += (int)PORT_F(char*, o, 0xc);
            i++;
            fn_8027FE8C(PORT_F(char*, e, 0x78), a);
            off += 0xb0;
        } while (i < PORT_F(S32, o, 4));
    }
}
