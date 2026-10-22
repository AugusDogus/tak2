#include "port/types.h"
extern "C" {
extern char lbl_803A8040[];
char* fn_80191044(char* d, const char* s, int n);   // strncpy
}
// Copies the name (up to 0x64) into the global buffer and terminates it.
extern "C" void fn_802020E4(void* unused, const char* s)
{
    fn_80191044(lbl_803A8040, s, 0x64);
    lbl_803A8040[0x1f] = 0;
}
