#ifndef GAME_FLAGS_H
#define GAME_FLAGS_H
#include "port/types.h"
#include "game/check.h"
// One-word and small value types. They have written copy operations because the compiler treats such classes
// differently from plain integers: they are copied through memory, not kept in registers.

// Set of collision layers, or any other flag word that is passed by reference.
struct Flags {
    U32 v;
    Flags() {}
    explicit Flags(U32 x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    void operator&=(const Flags& o) { v &= o.v; }
    Flags operator|(const Flags& o) const { return Flags(v | o.v); }
    Flags operator&(const Flags& o) const { return Flags(v & o.v); }
    Flags operator~() const { Flags r(~v); return r; }
    // The same in two steps, through a copy: other code. For callers that do not match with the operators.
    Flags Plus(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags Only(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
    void Clear() { v = 0; }
};
SIZE_CHECK(Flags, 0x4);

// Word made of several fields; a field is set by its value and its mask. No copy operations.
struct Bits {
    U32 v;
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    // In two steps: the compiler combines this form less.
    void Set2(U32 x, U32 mask)
    {
        v &= ~mask;
        v |= x & mask;
    }
    U32 Get(U32 mask) const { return v & mask; }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
SIZE_CHECK(Bits, 0x4);

// 16-byte id, copied word by word (class ids: value, mask, mask of the subclasses, shift).
struct Id16 {
    S32 a, b, c, d;
    Id16& operator=(const Id16& o)
    {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
        return *this;
    }
};
SIZE_CHECK(Id16, 0x10);

// 24-bit index, low byte first.
struct Index24 {
    U8 b[3];
    int Get() const { return b[0] | (b[1] << 8) | (b[2] << 16); }
};
SIZE_CHECK(Index24, 0x3);
#endif
