#include "port/types.h"
extern "C" {
extern char lbl_80345D08[];           // vtable: base class
extern char lbl_8036E0E8[];           // vtable: middle class
extern char lbl_8036D630[];           // vtable: most-derived class
extern char lbl_80345CF0[];           // vtable: functor member at +0xf4
}
inline void* operator new(unsigned, void* p) { return p; }

// Copy constructor of a three-level polymorphic class (vptr at +4) with a functor member. Each
// level is a user-visible inline copy constructor that stores its own vtable symbol, because the
// compiler-generated classes would define _vt symbols here.
struct Base {
    S32 base; GP(char) vptr;
    Base(const Base& o) { vptr = lbl_80345D08; base = o.base; }
};
struct Block { U32 data[0xe8 / 4]; };
struct Middle : Base {
    Block mid;
    Middle(const Middle& o) : Base(o) { vptr = lbl_8036E0E8; mid = o.mid; }
};
struct Method { S32 index; U32 fn; };     // pointer to member
struct Functor {
    GP(char) vptr; S32 owner; Method m;
    Functor(const Functor& o) { vptr = lbl_80345CF0; owner = o.owner; m = o.m; }
};
struct Obj : Middle {
    S32 f0;
    Functor hook;
    S32 i104; F32 f108, f10c, f110;
    S32 i114, i118, i11c, i120;
    F32 f124, f128;
    S32 i12c;
    Obj(const Obj& o) : Middle(o), f0(o.f0), hook(o.hook), i104(o.i104), f108(o.f108), f10c(o.f10c) {
        vptr = lbl_8036D630;
        f110 = o.f110;
        i114 = o.i114; i118 = o.i118; i11c = o.i11c; i120 = o.i120;
        f124 = o.f124; f128 = o.f128;
        i12c = o.i12c;
    }
};
extern "C" Obj* fn_8000FC28(Obj* d, const Obj* s) { return new (d) Obj(*s); }
