// Adapted from mitsevox/n100f (Scooby-Doo! Night of 100 Frights decompilation), CC0-1.0.
#include "ngcsdk.h"
#include "binkngc.h"

#define CNTLZW(x) ({ U32 _r; __asm__("cntlzw %0,%1" : "=r"(_r) : "r"(x)); _r; })

#define SUBMUL64(hi, lo, q, d) __asm__("mulhwu %1,%4,%5\n\tmullw %0,%4,%5\n\tsubfc %3,%0,%3\n\tsubfe %2,%1,%2" : "=&r"(_pl), "=&r"(_ph), "+r"(hi), "+r"(lo) : "r"(q), "r"(d))

static inline U32 div64(U32 hi, U32 lo, U32 d)
{
    U32 inv, q, dh, s, t;
    U32 _pl, _ph;
    int sh, m;

    if ((d & (d - 1)) == 0)
    {
        U32 s = CNTLZW(d);
        return (lo >> (31 - s)) | (hi << (s + 1));
    }

    inv = 0xFFFFFFFF / d;
    dh = (d + 0xFFFF) >> 16;
    q = 0;
    if (dh)
    {
        s = CNTLZW(hi);
        q = (hi << s) / dh;
        sh = 16 - s;
        m = sh >> 31;
        q >>= -sh & m;
        q <<= sh & ~m;
        SUBMUL64(hi, lo, q, d);
    }

    while (hi)
    {
        t = inv * hi;
        SUBMUL64(hi, lo, t, d);
        q += t;
    }

    return q + lo / d;
}

U32 mult64anddiv(U32 a, U32 b, U32 d)
{
    U32 hi, lo;
    __asm__("mulhwu %1,%2,%3\n\tmullw %0,%2,%3" : "=&r"(lo), "=&r"(hi) : "r"(a), "r"(b));
    return div64(hi, lo, d);
}

U32 mult64andshift(U32 a, U32 b, U32 s)
{
    U32 hi, lo;
    __asm__("mulhwu %1,%2,%3\n\tmullw %0,%2,%3" : "=&r"(lo), "=&r"(hi) : "r"(a), "r"(b));
    return (lo >> s) | (hi << (32 - s));
}

void radmemset16(void* dest, U16 value, U32 count)
{
    U32 n = count >> 1;
    U32 v = (value << 16) | value;
    U32* d = (U32*)dest;

    while (n--)
        *d++ = v;

    if (count & 1)
        *(U16*)d = value;
}

U32 RADTimerRead(void)
{
    static U64 starttime = 0;
    U64 t = OSGetTime();
    U32 q;

    if (starttime == 0)
        starttime = t;

    t -= starttime;
    q = (U32)((t >> 32) * 106048);
    t -= (U64)q * 40500;
    return q + (U32)((t * 0xCF2049A1) >> 47);
}
