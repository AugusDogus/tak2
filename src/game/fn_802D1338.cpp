#include "port/types.h"
extern "C" {
extern char lbl_80389498[];
void fn_802C68FC(void*, int);
}
struct Text { char d[0x30]; ~Text() { fn_802C68FC(this, 2); } };
struct Row {
    Text t0, t1, t2, t3, t4, t5, t6, t7;
    ~Row() {}
};
struct Pair {
    Text a, b;
    ~Pair() {}
};
struct Quad {
    Text t0, t1, t2, t3;
    ~Quad() {}
};
struct Panel {
    Text t0;
    S32 n;
    Pair p34, p94, pf4, p154, p1b4;
    Text t214;
    Quad q244, q304;
    Row rows[4];
    Pair pairs[4];
    GP(char) vt;
    ~Panel() { vt = lbl_80389498; }
};
extern "C" void fn_802D1338(Panel* o, int flags) {
    o->~Panel();
    if (flags & 1) delete (char*)o;
}
