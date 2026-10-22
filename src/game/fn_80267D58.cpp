#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80262758(void* c, float a, float b);
void fn_80268B6C(void* o);
void fn_80268C28(void* o);
}
struct Ob { char d[0x54]; VS6(a) virtual float Get(); };   // vptr at +0x54, slot 6 (name only)
// Pushes the virtual's value and the stored one (+0xa0) to the member (+8) when present, then refreshes.
extern "C" void fn_80267D58(char* o)
{
    char* c = PORT_F(char*, o, 8);
    if (c) fn_80262758(c, ((Ob*)o)->Get(), PORT_F(F32, o, 0xa0));
    fn_80268B6C(o);
    fn_80268C28(o);
}
