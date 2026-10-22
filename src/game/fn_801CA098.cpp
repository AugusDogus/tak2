#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
extern const F32 lbl_8037B090[];
int fn_801CA030(void* o);
void fn_801C0E70(void* slot);
void fn_802602B8(char* p, float f);
}
// Update then release the handle at +8; when +0xc is set, applies a constant to the global at +0xcc. Returns the update result.
extern "C" int fn_801CA098(char* o)
{
    int r = fn_801CA030(o);
    fn_801C0E70(o + 8);
    if (PORT_F(S32, o, 0xc)) fn_802602B8((char*)lbl_80405788 + 0xcc, lbl_8037B090[0]);
    return r;
}
