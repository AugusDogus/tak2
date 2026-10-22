#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80190DEC(char* d);
void fn_80190CB4(char* d, char* s);
}
extern "C" char* fn_802DEF14(int a, int b, char* name, char* out)
{
    char* o = out;
    char* n = name;
    fn_80190DEC(o);
    fn_80190CB4(o, n);
    return o;
}
