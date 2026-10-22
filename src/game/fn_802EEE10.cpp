#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8029B3C8(char* p, int a);
extern "C" void fn_802EEE10(int u, char* e, int n)
{
    if (n > 0) {
        char* p = e;
        int cnt = n;
        do {
            fn_8029B3C8(p, 0);
            p += 0x1c0;
        } while (--cnt);
    }
}
