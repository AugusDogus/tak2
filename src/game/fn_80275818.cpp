#include "port/types.h"
struct Chunk { U16 type, flags; S32 size; };
struct Loader { char pad[0x4c]; Chunk hdr; };
extern "C" {
extern Loader lbl_803D6DE0;
void fn_8027585C(int);                   // consume
void fn_80275914(int);
}
// Step past the current chunk's data.
extern "C" void fn_80275818(char*)
{
    Loader* l = &lbl_803D6DE0;
    if (l->hdr.flags & 1) fn_8027585C(l->hdr.size);
    else fn_80275914(l->hdr.size);
}
