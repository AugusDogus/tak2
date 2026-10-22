#include "port/types.h"
extern "C" {
extern GP(char) lbl_8039AA8C[];
void fn_80073958(void*, const char*);
}
// Select name table entry k.
extern "C" void fn_800743A4(void* o, int k)
{
    fn_80073958(o, lbl_8039AA8C[k]);
}
