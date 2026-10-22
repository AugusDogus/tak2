#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382490[];
void fn_80264784(void* o, int, int, int);
void fn_80263EF8(void* p);
void fn_802640F8(void* o);
void fn_80264104(void* o, int v);
}
// Constructor: base init, table pointer, parameter block (+0x40) and reset.
extern "C" char* fn_80264054(char* o, int pa4, int pa5, int pa6)
{
    fn_80264784(o, pa4, pa5, pa6);
    PORT_F(char*, o, 0x3c) = lbl_80382490;
    fn_80263EF8(o + 0x40);
    fn_802640F8(o);
    fn_80264104(o, 0);
    return o;
}
