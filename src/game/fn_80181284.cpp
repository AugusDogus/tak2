// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
struct Style { char b[0x154]; };
extern "C" int fn_80187BC8(Style* d, const Style* s);    // assignment, returns d
struct Block20 { S32 v[8]; };
struct Block24 { S32 v[9]; };
struct Pair { S32 a, b; };
struct Widget {
    S32 m0, m4, m8, mc;
    Style style;                         // +0x10
    S32 m164;
    Block20 b168;                        // +0x168
    S32 m188, m18c, m190, m194;
#ifdef TAK2_HOST
    U32 vptr;                            // +0x198
#else
    virtual ~Widget();                   // vptr +0x198
#endif
    void Assign(const Widget& o)
    {
        m0 = o.m0;
        m4 = o.m4;
        m8 = o.m8;
        mc = o.mc;
        fn_80187BC8(&style, &o.style);
        m164 = o.m164;
        b168 = o.b168;
        m188 = o.m188;
        m18c = o.m18c;
        m190 = o.m190;
        m194 = o.m194;
    }
};
struct Item {
    S32 a, b;
#ifdef TAK2_HOST
    U32 vptr;                            // +0x8
    Item& operator=(const Item& o) { a = o.a; b = o.b; return *this; }
#else
    virtual ~Item();                     // vptr +0x8, kept by the generated assignment
#endif
};
struct Text : Widget {
    S32 m19c;
    Item item;                           // +0x1a0
    Block24 b1ac;                        // +0x1ac
    S32 m1d0, m1d4;
    Pair p1d8, p1e0;
    S32 m1e8;
    void Assign(const Text& o)
    {
        Widget::Assign(o);
        m19c = o.m19c;
        item = o.item;
        b1ac = o.b1ac;
        m1d0 = o.m1d0;
        m1d4 = o.m1d4;
        p1d8 = o.p1d8;
        p1e0 = o.p1e0;
        m1e8 = o.m1e8;
    }
};
// Assignment of a 0x1ec-byte text widget, member by member; the two vptrs inside it (+0x198 and +0x1a8) keep their
// value. Returns the destination.
extern "C" Text& fn_80181284(Text& d, const Text& s) { d.Assign(s); return d; }
