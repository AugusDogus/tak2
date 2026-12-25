#include "port/types.h"
struct Quad { S32 v[4]; };
struct Pair { S32 a, b; };
struct Id {
    S32 a, b, c, d;
    void Set(int x, int y, int z, int w) { a = x; b = y; c = z; d = w; }
    Id& operator=(const Id& o) { Set(o.a, o.b, o.c, o.d); return *this; }
};
struct M44 {
    F32 m[16];
    M44& operator=(const M44& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2]; m[3] = b.m[3];
        m[4] = b.m[4]; m[5] = b.m[5]; m[6] = b.m[6]; m[7] = b.m[7];
        m[8] = b.m[8]; m[9] = b.m[9]; m[10] = b.m[10]; m[11] = b.m[11];
        m[12] = b.m[12]; m[13] = b.m[13]; m[14] = b.m[14]; m[15] = b.m[15];
        return *this;
    }
};
// Elements with their own operator=: the array members are then copied one element at a time.
struct LayerData { S32 v[8]; };
struct Layer { LayerData d; Layer& operator=(const Layer& o) { d = o.d; return *this; } };
struct Entry { Pair d; Entry& operator=(const Entry& o) { d = o.d; return *this; } };
struct Layers { Layer v[4]; };
struct Entries { Entry v[4]; };
struct Settings {
    Quad head;          // 0x00
    S32 f10;
    Pair p14, p1c, p24, p2c, p34;
    F32 f3c;
    Id id40, id50;
    Layers layers;      // 0x60
    Entries entries;    // 0xe0
    Pair p100, p108;
    M44 matrix;         // 0x110
    S32 f150;
};
// Assignment of a 0x154-byte settings record, member by member. Returns the destination.
extern "C" Settings& fn_80187BC8(Settings& d, const Settings& s)
{
    d.head = s.head;
    d.f10 = s.f10;
    d.p14 = s.p14;
    d.p1c = s.p1c;
    d.p24 = s.p24;
    d.p2c = s.p2c;
    d.p34 = s.p34;
    d.f3c = s.f3c;
    d.id40 = s.id40;
    d.id50 = s.id50;
    d.layers = s.layers;
    d.entries = s.entries;
    d.p100 = s.p100;
    d.p108 = s.p108;
    d.matrix = s.matrix;
    d.f150 = s.f150;
    return d;
}
