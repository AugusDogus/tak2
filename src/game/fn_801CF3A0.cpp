#include "port/types.h"
extern "C" {
extern char lbl_8037B2D0[];              // "CMP1"
int memcmp(const void*, const void*, int);   // memcmp
}
// Unpacked size of a CMP1 block, 0 when p is not one.
extern "C" int Compress__GetUnpackedSize(char* p)
{
    if (!p) return 0;
    if (memcmp(p, lbl_8037B2D0, 4)) return 0;
    return *(S32*)(p + 4);
}
