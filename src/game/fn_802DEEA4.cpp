#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80389ED8[];
void fn_80190DEC(char* d);
int fn_80190E70(char* s);
void fn_80190CB4(char* d, char* s);
}
extern "C" void fn_802DEEA4(int a, int b, char* name, char* out)
{
    char* o = out;
    char* n = name;
    fn_80190DEC(o);
    int len = fn_80190E70(o);
    if (len > 0) {
        if (o[len - 1] != 0x5c) fn_80190CB4(o, lbl_80389ED8);
    }
    fn_80190CB4(o, n);
}
