#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D6D6C(void* p, int a);
void fn_802D2124(void* p, int a);
void fn_802CD700(void* o, int a);
}
extern "C" void fn_802DC474(char* o, int a)
{
    fn_802D6D6C(o + 0x61b4, 2);
    char* p = o + 0x5e6c;
    fn_802D2124(o + 0x6018, 2);
    fn_802D2124(p, 2);
    fn_802D6D6C(o + 0x5c80, 2);
    fn_802CD700(o, a);
}
