#include "port/types.h"
extern "C" unsigned fn_801BD404(void*);
// Payload size plus alignment padding.
extern "C" int MemBlock__GetSizePlusPadding(U32* b) {
    unsigned h = *b;
    unsigned s = h & 0x7ffffff;
    if (h & 0x4000000) s |= 0xf8000000;
    unsigned pad = 0;
    unsigned u = fn_801BD404(b);
    unsigned ad = (unsigned)b + 4;
    unsigned r = ad % u;
    if (r) pad = u - r;
    return s + pad;
}
