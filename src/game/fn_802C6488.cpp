#include "port/types.h"
#include "game/vtab.h"
struct Con { char pad[8]; VS1(a) virtual void Begin(); virtual void Dirty(int, int, int, int); };
struct Cell {
    unsigned char ch, attr;
    void Set(int c, int a) { ch = c; attr = a; }
};
struct Rect {
    S32 left, top, right, bottom;
    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
};

// Text mode window: drawn as a frame of character cells into an 80 column buffer (0xa0 bytes per line)
struct Win {
    S32 style;
    char title[0x50];
    S32 titleLen;
    Rect rect;
    char pad68[0xc];
    S32 visible;
    S32 x78;
    GP(Cell) base;
    S32 stride;
    S32 buffered;
};
extern "C" {
extern GP(Con) lbl_80405914;
extern GP(unsigned char) lbl_803A96CC[];
}
extern "C" void fn_802C6488(Win* o)
{
    if (!o->visible)
        return;
    if (o->buffered)
        return;
    Rect& r = o->rect;
    int w = r.Width();
    char* row = (char*)o->base + ((o->rect.left - 1) << 1);
    Cell* p = (Cell*)(row + (o->rect.top - 1) * 0xa0);
    int adj = o->stride - ((w + 2) << 1);
    int inner = w - 4;
    if (o->style == -1)
        return;
    if (lbl_80405914)
        lbl_80405914->Begin();
    p->Set(lbl_803A96CC[o->style][0], 0xf);
    p++;
    if (o->titleLen > 0 && inner > 0) {
        p->Set(lbl_803A96CC[o->style][8], 0xf);
        p++;
        p->Set(' ', 0xf);
        p++;
        int i;
        int n;
        if (o->titleLen < inner)
            n = o->titleLen;
        else
            n = inner;
        for (i = 0; i < n; i++) {
            p->Set(o->title[i], 0xf);
            p++;
        }
        p->Set(' ', 0xf);
        p++;
        p->Set(lbl_803A96CC[o->style][9], 0xf);
        p++;
        n = inner - o->titleLen;
        for (i = 0; i < n; i++) {
            p->Set(lbl_803A96CC[o->style][1], 0xf);
            p++;
        }
    } else {
        for (int k = 0; k < w; k++) {
            p->Set(lbl_803A96CC[o->style][1], 0xf);
            p++;
        }
    }
    p->Set(lbl_803A96CC[o->style][2], 0xf);
    p++;
    p = (Cell*)((char*)p + adj);
    for (int y = 0; y < o->rect.Height(); y++) {
        p->Set(lbl_803A96CC[o->style][3], 0xf);
        p = (Cell*)((char*)p + ((w + 1) << 1));
        p->Set(lbl_803A96CC[o->style][4], 0xf);
        p++;
        p = (Cell*)((char*)p + adj);
    }
    p->Set(lbl_803A96CC[o->style][5], 0xf);
    p++;
    for (int k = 0; k < w; k++) {
        p->Set(lbl_803A96CC[o->style][6], 0xf);
        p++;
    }
    p->Set(lbl_803A96CC[o->style][7], 0xf);
    p++;
    if (lbl_80405914)
        lbl_80405914->Dirty(0, 0, 0x4f, 0x2a);
}
