#include "port/types.h"
// Signed 27-bit payload size from the header word.
extern "C" int fn_801BD370(U32* b) {
    unsigned h = *b;
    unsigned s = h & 0x7ffffff;
    if (h & 0x4000000) s |= 0xf8000000;
    return s;
}
