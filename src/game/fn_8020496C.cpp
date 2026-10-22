#include "port/types.h"
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_8037D9E8[], lbl_8037D9F4[], lbl_8037DA08[];
void fn_801E1DF8(void* g, int a, int b);
void fn_801E1DFC(void* g);
void fn_801E1E00(void* g, const char* s);
char* fn_801E1E58(void* g, const char* a, const char* b);
int fn_801D5974(void* o, char* name, int a);
}
// Reads the name from the cursor and, when non-empty, forwards it to fn_801D5974; returns 1 when empty.
extern "C" int fn_8020496C(char* o, int a)
{
    fn_801E1DF8(lbl_803D55F4, PORT_F(S32, o, 0x1b4), PORT_F(S32, o, 0x1b0));
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, lbl_8037D9E8);
    char* r = fn_801E1E58(lbl_803D55F4, lbl_8037D9F4, lbl_8037DA08);
    if (!r || !*(unsigned char*)r) return 1;
    return fn_801D5974(PORT_F(char*, o, 0x80), r, a);
}
