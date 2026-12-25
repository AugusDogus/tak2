// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_8036E710[], lbl_8036A618[];     // vtables (base, final)
struct Pair { S32 a, b; };
struct Block { S32 v[26]; };
struct Base {
    S32 m0, m4;
    Vec3f v8, v14, v20;
    F32 f2c, f30, f34;
    S32 m38;
    F32 f3c;
    S32 m40, m44;
    GP(char) vt;                         // +0x48
    Base(const Base& o)
    {
        vt = lbl_8036E710;
        m0 = o.m0;
        m4 = o.m4;
        v8 = o.v8;
        v14 = o.v14;
        v20 = o.v20;
        f2c = o.f2c;
        f30 = o.f30;
        f34 = o.f34;
        m38 = o.m38;
        f3c = o.f3c;
        m40 = o.m40;
        m44 = o.m44;
    }
};
struct Derived : Base {
    S32 m4c;
    Vec3f v50;
    F32 f5c;
    S32 m60;
    Vec3f v64;
    Pair p70;
    Block b78;
    F32 fe0;
    Derived(const Derived& o) : Base(o)
    {
        vt = lbl_8036A618;
        m4c = o.m4c;
        v50 = o.v50;
        f5c = o.f5c;
        m60 = o.m60;
        v64 = o.v64;
        p70 = o.p70;
        b78 = o.b78;
        fe0 = o.fe0;
    }
};
inline void* operator new(unsigned, void* p) { return p; }
// Copy constructor of a 0xe4-byte class with its vptr at +0x48: the vptr is set (base, then final vtable) and every
// member copied. Returns d.
extern "C" Derived* fn_80182FF0(Derived* d, const Derived& s)
{
    new (d) Derived(s);
    return d;
}
