#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x6a48]; S32 v6a48; };
extern "C" void fn_802D24E4(void* p, int a, int b, int c, int d, int e);
extern "C" int fn_802CC950(char* o, int a, int b, int c)
{
    fn_802D24E4(o + 0x1b0, b, c, 0, 1, 1);
    fn_802D24E4(o + 0x2f20, b, c + 9, 0, 1, 1);
    ((O*)o)->v6a48 = a;
    return 1;
}
