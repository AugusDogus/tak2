#include "port/types.h"
struct Buf { S32 size; char pad[0x3c]; S32 index; S32 offset; };
extern "C" Buf lbl_803D6F84;
// Flip the double buffer.
extern "C" void fn_8029EBC0(void)
{
    Buf* b = &lbl_803D6F84;
    int i = b->index;
    b->index = i ^ 1;
    b->offset = i * (4 * lbl_803D6F84.size);
}
