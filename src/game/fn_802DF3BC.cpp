#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802DEF9C(int a, char* b);
void fn_802E1DDC(int a, int m, float f, float g);
void fn_802E1E3C(int a, int m1, float f1, float f2, float f3, float f4, int m2);
}
extern "C" int fn_802DF3BC(int a, int b, char* c)
{
    int r = fn_802DEF9C(a, c + 0xe0);
    fn_802E1DDC(b, r, *(F32*)(c + 0xe0), *(F32*)(c + 0xe4));
    int m = fn_802DEF9C(a, c + 0x108);
    int n = fn_802DEF9C(a, c + 0x130);
    fn_802E1E3C(b, m, *(F32*)(c + 0x108), *(F32*)(c + 0x10c), *(F32*)(c + 0x130), *(F32*)(c + 0x134), n);
    return 1;
}
