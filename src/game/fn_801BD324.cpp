#include "port/types.h"
extern "C" unsigned fn_801BD404(void*);
// Padding needed to align the payload (block + 4) to the block's alignment unit.
extern "C" unsigned MemBlock__AlignmentPadding(U32* b) {
    unsigned pad = 0;
    unsigned u = fn_801BD404(b);
    unsigned ad = (unsigned)b + 4;
    unsigned r = ad % u;
    if (r) pad = u - r;
    return pad;
}
