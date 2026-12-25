#include "port/types.h"
inline void* operator new(unsigned, void* p) { return p; }
template <class T> static inline void Copy(T* d, const T* s, int n) { while (n--) *d++ = *s++; }
struct Sub { char a[0x278]; Sub(const Sub&) asm("fn_802B16C0"); };  // out a1=1
struct V3 { F32 x, y, z; };
struct V4 { F32 x, y, z, w; };
struct Blk { S32 w[23]; };
struct M4 {
    F32 m[16];
    M4(const M4& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        m[12] = o.m[12]; m[13] = o.m[13]; m[14] = o.m[14]; m[15] = o.m[15];
    }
};
// The original is the compiler-generated copy constructor; it is written out here because a
// generated one cannot carry the symbol name.
struct Obj {
    S32 i0, i4, i8;
    Sub sub;
    M4 m;
    V3 v;
    S32 i2d0, i2d4, i2d8, i2dc;
    S32 a2e0[5];
    S32 a2f4[5];
    F32 a308[5];
    S32 i31c;
    U16 h320;
    S32 i324, i328;
    V4 q;
    S32 i33c, i340, i344, i348;
    Blk blk;
    Obj(const Obj& o)
        : i0(o.i0), i4(o.i4), i8(o.i8), sub(o.sub), m(o.m), v(o.v),
          i2d0(o.i2d0), i2d4(o.i2d4), i2d8(o.i2d8), i2dc(o.i2dc)
    {
        Copy(a2e0, o.a2e0, 5);
        Copy(a2f4, o.a2f4, 5);
        Copy(a308, o.a308, 5);
        i31c = o.i31c;
        h320 = o.h320;
        i324 = o.i324;
        i328 = o.i328;
        q = o.q;
        i33c = o.i33c;
        i340 = o.i340;
        i344 = o.i344;
        i348 = o.i348;
        blk = o.blk;
    }
};
extern "C" Obj* fn_802B139C(Obj* d, const Obj* s)
{
    new (d) Obj(*s);
    return d;
}
