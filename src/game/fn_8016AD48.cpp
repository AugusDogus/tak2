#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
char* fn_8016AB04(char*);
}
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
// curve segment (vptr at +0x14): vtable entry 0x18 = position at parameter t
static inline Vec3f At(char* c, float t) { return VFN(Vec3f, (char*, float), c, 0x14, 0x18)(VTHIS(c, 0x14, 0x18), t); }

static inline Vec3f Div(const Vec3f& v, float s) { return v * (1.0f / s); }

// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=f1=0.5
// Midpoint of the segment's position and its partner's (fn_8016AB04) at parameter t.
extern "C" Vec3f fn_8016AD48(char* c, float t) {
    char* o = fn_8016AB04(c);
    Vec3f a, b, r;
    a = At(c, t);
    b = At(o, t);
    r = Div(a + b, 2.0f);
    return r;
}
