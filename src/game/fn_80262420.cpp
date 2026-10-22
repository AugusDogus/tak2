#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80314A7C(void* o);
void fn_80310400(void* o);
}
// Tears the object down and clears the handle (+8) of its member (+0x14).
extern "C" void fn_80262420(char* o)
{
    char* m = PORT_F(char*, o, 0x14);
    fn_80314A7C(o);
    fn_80310400(o);
    PORT_F(S32, m, 8) = 0;
}
