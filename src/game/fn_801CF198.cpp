#include "port/types.h"
extern "C" int compress2(unsigned char* dest, U32* destLen, const unsigned char* src, unsigned srcLen, int level);
// Compress srcLen bytes of src into dest (capacity cap) at level 9; returns the compressed size, 0 on failure.
extern "C" unsigned Compress__DeflateBuffer(const unsigned char* src, unsigned char* dest, unsigned srcLen, unsigned cap)
{
    PORT_TEMP0(U32, n);   // passed by address to compress2 (guest stack on the host)
    n = cap;
    if (compress2(dest, &n, src, srcLen, 9) == 0) return n;
    return 0;
}
