#include "port/types.h"
extern "C" {
extern const char lbl_8037B2C4[], lbl_8037B2B8[];
void fn_801BFA14(int f, const char* s, int n);
}
// Write "<prefix>s<newline>" (s of n bytes) to the file at +0xc.
extern "C" void fn_801CEB50(char* o, const char* s, int n)
{
    fn_801BFA14(PORT_F(S32, o, 0xc), lbl_8037B2C4, 1);
    fn_801BFA14(PORT_F(S32, o, 0xc), s, n);
    fn_801BFA14(PORT_F(S32, o, 0xc), lbl_8037B2B8, 1);
}
