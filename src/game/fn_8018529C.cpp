#include "port/types.h"
struct V3 { S32 x, y, z; };
struct R { char vp[4]; S32 a; V3 b, c; U16 d; U8 e; F32 f; S32 g; S32 h; S32 i; F32 j; V3 k; R& operator=(const R& o) { a = o.a; b = o.b; c = o.c; d = o.d; e = o.e; f = o.f; g = o.g; i = o.i; j = o.j; k = o.k; return *this; } };
extern "C" void fn_8018529C(char* d, R* s) { PORT_F(S32, d, 0) = 1; *(R*)(d + 0x14) = *s; }
