#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80190E70(const char* s);
char* fn_801BA0CC(int n, int a);
void fn_80190DEC(char* d, const char* s);
void fn_802AB5E4(void* o, int i, char* p, int a, int b);
void fn_802AB788(void* o, int i, int n);
}
extern "C" void fn_802AB9CC(void* o, int i, int n, const char* str)
{
    char* p = fn_801BA0CC(fn_80190E70(str) + 1, 8);
    fn_80190DEC(p, str);
    fn_802AB5E4(o, i, p, 0, 1);
    fn_802AB788(o, i, n);
}
