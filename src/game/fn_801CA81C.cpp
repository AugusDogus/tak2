#include "port/types.h"
extern "C" {
extern S32 lbl_803C5D1C[];   // { value, mask }
void fn_801CA6EC(void* set, int mask, int a, int b, void* only);
}
// Dispatch to the listener of target (directly when it carries the marker bits, else through the set's resolver at +0xa0).
extern "C" void fn_801CA81C(char* set, int mask, int a, int b, S32* target)
{
    if (!target) {
        fn_801CA6EC(set, mask, a, b, 0);
        return;
    }
    S32* g = lbl_803C5D1C;
    if ((target[0] & g[1]) == lbl_803C5D1C[0]) {
        fn_801CA6EC(set, mask, a, b, (char*)target + 0x194);
    } else if (PORT_F(void*, set, 0xa0)) {
        void* r = PORT_FNAT(void*, (void*), set, 0xa0)(target);
        if (r) fn_801CA6EC(set, mask, a, b, r);
    }
}
