#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=1
#include "game/vtab.h"
struct G { char pad[8]; VS1(a) virtual void Begin(); virtual void Dirty(int l, int t, int r, int b); };
struct Rect { S32 l, t, r, b; };
struct O {
    char pad[0x58];
    Rect r;
    S32 cx, cy;
    S32 i70, i74, tab;
};
extern "C" {
extern GP(G) lbl_80405914;
char* fn_802C644C(O*, int, int);         // cell address
int fn_802C60C0(O*, int);                // scroll
}
static inline void Dirty(int l, int t, int r, int b) { if (lbl_80405914) lbl_80405914->Dirty(l, t, r, b); }
struct Con : O {
    int NewLine(int left, int last)
    {
        cx = left;
        if (cy == last) return fn_802C60C0(this, 1);
        cy++;
        return 1;
    }
    void Put(const char* s, int n, int attr)
    {
        char* p = fn_802C644C(this, cx, cy);
        signed char a = attr;
        do {
            p[0] = *s++;
            p[1] = a;
            p += 2;
        } while (--n > 0);
        cx++;
    }
};
extern "C" int fn_802C5B94(Con* o, const char* s, int wrap, int attr)
{
    if (!o->i74) return 0;
    int last = o->r.b - 1;
    int left = o->r.l;
    int right = o->r.r;
    if (lbl_80405914) lbl_80405914->Begin();
    int col = o->cx;
    int row = o->cy;
    for (; *s; s++) {
        signed char c = *s;
        if (c == '\r') {
            o->cx = left;
        } else if (c == '\n') {
            if (!o->NewLine(left, last)) break;
        } else if (c == '\t') {
            for (int i = 0; i++ < o->tab && o->cx < right;) {
                o->Put(" ", 1, attr);
                if (o->cx == right && wrap) {
                    if (!o->NewLine(left, last)) break;
                }
            }
        } else if (o->cx < right) {
            o->Put(s, 1, attr);
            if (o->cx == right && wrap) {
                if (!o->NewLine(left, last)) break;
            }
        }
    }
    if (row == o->cy) {
        Dirty(col, o->cy, o->cx, o->cy);
    } else {
        Dirty(0, row, 0x50, o->cy);
    }
    return 1;
}
