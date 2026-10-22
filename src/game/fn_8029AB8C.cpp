#include "port/types.h"
#include "game/vtab.h"
extern "C" { void fn_8029CBFC(int a, int i, int b, int c); }
extern "C" void fn_8029AB8C(int a, int b, int c)
{
    int i = 0;
    do {
        fn_8029CBFC(a, i, b, c);
        i++;
    } while (i <= 4);
}
