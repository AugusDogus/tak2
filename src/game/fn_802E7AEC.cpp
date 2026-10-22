#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; char a[0x28]; GP(U16) p2c; };
extern "C" {
extern char lbl_8038A13C[];
int fn_8018E650(char* d, char* f, ...);
int fn_80190E70(char* s);
void fn_801CEB50(int a, char* s, int n);
}
extern "C" void fn_802E7AEC(O* o, int i)
{
    char buf[0x50];
    fn_8018E650(buf, lbl_8038A13C, o->p2c[i]);
    int h = o->v0;
    fn_801CEB50(h, buf, fn_80190E70(buf));
}
