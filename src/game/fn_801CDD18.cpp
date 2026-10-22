#include "port/types.h"
extern "C" {
extern S32 lbl_804056A0;
void fn_80191044(void* d, const char* s, int n);   // a string (was int: a truncated pointer on the host; 2026-10-07)
void fn_801C307C(int g, int h, int a, void* d, int n, int z, int c, void* o);
}
// Copies n bytes (fn_80191044) into d and forwards the block with the handle at +0x1c.
extern "C" void fn_801CDD18(char* o, char* d, int a, const char* s, int n, int c)
{
    fn_80191044(d, s, n);
    if (PORT_F(S32, o, 0x1c)) fn_801C307C(lbl_804056A0, PORT_F(S32, o, 0x1c), a, d, n, 0, c, o);
}
