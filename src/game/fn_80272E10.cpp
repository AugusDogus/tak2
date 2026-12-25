#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D6D58[];
int MemFree(void* p);
void* memset(void* p, int c, unsigned n);
}
// Frees the two blocks of the state and clears it.
extern "C" void Database__Shutdown(void)
{
    char* g = (char*)lbl_803D6D58;
    if (lbl_803D6D58[0]) MemFree((void*)lbl_803D6D58[0]);
    if (PORT_F(S32, g, 0x20)) MemFree(PORT_F(char*, g, 0x20));
    memset(g, 0, 0x88);
}
