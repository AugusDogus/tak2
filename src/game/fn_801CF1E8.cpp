#include "port/types.h"
extern "C" int uncompress(char* dest, U32* destLen, const char* source, U32 sourceLen);   // uLongf is 32-bit on the console
// Inflate src (srcLen bytes) into dst (room for dstLen); bytes written, 0 on error.
extern "C" int Compress__InflateBuffer(const char* src, char* dst, U32 srcLen, U32 dstLen)
{
    PORT_TEMP0(U32, n);   // passed by address to guest code (guest stack on the host)
    n = dstLen;
    if (uncompress(dst, &n, src, srcLen)) return 0;
    return n;
}
