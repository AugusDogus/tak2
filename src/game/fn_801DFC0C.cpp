#include "port/types.h"
extern "C" {
char* fn_802AB650(void* o, int ch);
char* fn_801D5A28(const char* name);
void fn_802AB564(void* o, int ch, char* v);
}
// Sets the channel to the global object named by the object (in the channel)'s name (+0x94, +0x20); 0 when there is none.
extern "C" void fn_801DFC0C(char* o, int ch)
{
    char* p = fn_802AB650(o, ch);
    char* r = 0;
    if (p) r = fn_801D5A28(PORT_F(char*, p, 0x94) + 0x20);
    fn_802AB564(o, ch, r);
}
