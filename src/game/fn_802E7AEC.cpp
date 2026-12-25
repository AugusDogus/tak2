#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; char a[0x28]; GP(U16) p2c; };
extern "C" {
extern char lbl_8038A13C[];
int sprintf(char* d, char* f, ...);
int strlen(char* s);
void TableFile__WriteToken(int a, char* s, int n);
}
extern "C" void fn_802E7AEC(O* o, int i)
{
    char buf[0x50];
    sprintf(buf, lbl_8038A13C, o->p2c[i]);
    int h = o->v0;
    TableFile__WriteToken(h, buf, strlen(buf));
}
