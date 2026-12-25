#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_8027342C(int n);
char* fn_8027345C(void);
int Database__FindObjectByType(void* n, int a, int b, int c, int d, int e, int f, int g);
}
// Finds the first node accepting the request and returns its name (+0x11).
extern "C" char* Database__GetFileNameForObject(int a, int b)
{
    char* n = fn_8027342C(0xc);
    if (n) do {
        if (Database__FindObjectByType(n, 0xfffe, 0, a, b, 0, 0, 0)) return n + 0x11;
        n = fn_8027345C();
    } while (n);
    return 0;
}
