#include "port/types.h"
struct Loader { S32 flags; char pad04[0x10]; GP(char) data; GP(char) cur; };
extern "C" {
extern Loader lbl_803D6DE0;
extern GP(char) lbl_803D6DF4[];             // loader +0x14 (data)
void fn_801BAC74(char*);                 // free
void fn_801BA914(char*, int);            // shrink allocation
}
// Finish a load: keep (drop the reference), free (all consumed) or shrink the buffer to what was used.
extern "C" int fn_80275938(int done, int keep)
{
    if (keep) {
        lbl_803D6DF4[0] = 0;
    } else if (done == 1) {
        Loader* l = &lbl_803D6DE0;
        if (l->data) fn_801BAC74(l->data);
        l->data = (char*)keep;
    } else {
        Loader* l = &lbl_803D6DE0;
        if (!(l->flags & 8)) fn_801BA914(l->data, l->cur - l->data);
    }
    return 1;
}
