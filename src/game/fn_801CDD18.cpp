#include "port/types.h"
extern "C" {
extern S32 gConsole;
int strncpy(void* d, const char* s, int n);   // a string (was int: a truncated pointer on the host; 2026-10-07)
int fn_801C307C(int g, int h, int a, void* d, int n, int z, int c, void* o);
}
// Copies n bytes (strncpy) into d and forwards the block with the handle at +0x1c.
extern "C" void TuningTable__AddString(char* o, char* d, int a, const char* s, int n, int c)
{
    strncpy(d, s, n);
    if (PORT_F(S32, o, 0x1c)) fn_801C307C(gConsole, PORT_F(S32, o, 0x1c), a, d, n, 0, c, o);
}
