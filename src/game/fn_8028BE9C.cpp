#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6F2C[], lbl_803D6F38[];
char* fn_801BBBB8(void* l);
void SList__PushFront(void* l, void* p);
}
extern "C" char* InstancePool__Alloc(int a)
{
    char* n = fn_801BBBB8(lbl_803D6F2C);
    if (!n) return 0;
    SList__PushFront(lbl_803D6F38, n);
    PORT_F(S32, n, 4) = a;
    return n;
}
