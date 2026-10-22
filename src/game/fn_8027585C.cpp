#include "port/types.h"
struct Loader { S32 flags; char pad04[0x10]; GP(char) data; GP(char) cur; S32 avail; };
extern "C" {
extern Loader lbl_803D6DE0;
void memcpy(void*, const void*, ...);
void fn_80198560(char*, int);            // flush data cache
void fn_801BA914(char*, int);            // shrink allocation
}
// Consume n bytes of the load buffer (moving the rest down in streaming mode).
extern "C" void fn_8027585C(int n)
{
    Loader* l = &lbl_803D6DE0;
    if (lbl_803D6DE0.flags & 2) {
        memcpy(l->cur, l->cur + n, l->avail - n);
        fn_80198560(l->cur, l->avail - n);
        if (lbl_803D6DE0.flags & 8) {
            int k = (l->cur - l->data) + (l->avail - n);
            if (k) fn_801BA914(l->data, k);
        }
    } else {
        l->cur += n;
    }
    lbl_803D6DE0.avail -= n;
}
