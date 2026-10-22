#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80264AB4(void* a, void* p);
void fn_8026553C(void* p);
}
// Releases the two entries (+4, +8) of the owner (+0), resets the member (+0x38) and clears +0xc.
extern "C" void fn_80265080(char* o)
{
    if (PORT_F(S32, o, 0)) {
        fn_80264AB4(PORT_F(char*, o, 0), o + 4);
        fn_80264AB4(PORT_F(char*, o, 0), o + 8);
    }
    fn_8026553C(o + 0x38);
    PORT_F(S32, o, 0xc) = 0;
}
