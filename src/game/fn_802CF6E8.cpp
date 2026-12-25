// ppcdiff: vskip=r10   (the original has a dead `mr r10, r7` before the Index() call; the arity scan takes it for an argument)
// ppcdiff-plain: off the item count comes from the stubbed fn_802CC6C0 (up to 100000 items, step limit); steered counts below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400 PPC_RETF=fn_802D8510=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=9,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400 PPC_RETF=fn_802D8510=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400,0x8100AAA8=1,0x8100AAB4=1,0x8100AAC0=2,0x8300017c=0x85000000,0x83000218=1,0x830003b4=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400,0x8100AAA8=1,0x8100AAB4=1,0x8100AAC0=2,0x8300017c=0x85000000,0x83000218=1,0x830003b4=1 PPC_SEEDSTUB=1 PPC_RETF=fn_802DBEA0=0.5
// ppcdiff-run: PPC_RET=fn_802CC6C0=3
// ppcdiff-run: PPC_RET=fn_802CC6C0=6 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CC6C0=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CC6C0=4 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CC6C0=0
#include "port/types.h"
#include "game/vtab.h"
struct Color { F32 r, g, b, a; };
struct Extent { F32 x, y, x2, y2, w, h; };
struct Tex { char d[0x244]; S32 state; };
// Widget (vptr at +0x198, 0x19c bytes)
struct WidgetBase {
    char d[0x14];
    S32 image;                            // +0x14
    S32 mask;
    char pad1c[8];
    F32 x24, y;
    F32 w, h;                             // +0x2c
    char pad34[0x164 - 0x34];
    GP(Tex) tex;                          // +0x164
    char pad168[0x198 - 0x168];
};
struct Widget : WidgetBase {
    VS8(a) VS7(b)
    virtual void SetSize(float x, float y);                 // slot 15
    VS3(c)
    virtual void SetPos(float x, float y);                  // slot 19
    VS7(e)
    virtual void SetPivot(float x, float y);                // slot 27
    VS7(f)
    virtual void SetTint(float r, float g, float b, float a);   // slot 35
    VS8(g) VS7(h_)
    virtual void Update();                                  // slot 51
    VS8(i) VS1(j)
    virtual void SetBlend(int a, int b, int c, int d);      // slot 61
};
struct Text : WidgetBase { S32 vt; char pad19c[0x1ec - 0x19c]; };
struct Sprite : WidgetBase { S32 vt; };
// List entry (vptr at +0x10)
struct EntryBase {
    char d[0x10];
    VS8(a) VS1(b)
    virtual struct Entry* Next();                           // slot 9
    VS7(c)
    virtual int Index();                                    // slot 17
};
struct Entry : EntryBase {
    S32 x14;
    Text text;                            // +0x018
    Widget icons[2];                      // +0x204
};
struct List { S32 count; GP(Entry) head; S32 x8[3]; };
struct ScrollBar {                        // +0x9f0c
    char d[0x28];
    F32 y;
    F32 w, h;
    char pad34[0x60 - 0x34];
    F32 x60;
    char pad64[0x81c - 0x64];
};
// The page (vptr at +0x198)
struct PageBase : WidgetBase {
    VS8(a) VS8(b) VS8(c) VS8(d_) VS8(e) VS8(f) VS8(g) VS8(h_) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS8(p) VS8(q) VS2(r)
    virtual void SelectFirst();                             // slot 138
};
struct Page : PageBase {
    S32 x19c;
    char frame[0x2d14 - 0x1a0];           // +0x01a0
    Text header;                          // +0x2d14
    char pad2f00[0x2f10 - 0x2f00];
    char grid[0x5c80 - 0x2f10];           // +0x2f10
    Text title;                           // +0x5c80
    Sprite footer;                        // +0x5e6c
    char pad6008[0x9f0c - 0x6008];
    ScrollBar bar;                        // +0x9f0c
    Sprite cursor;                        // +0xa728
    char pada8c4[0xaa68 - 0xa8c4];
    S32 top, bottom;                      // +0xaa68
    List list;                            // +0xaa70
    GP(Entry) cur;                        // +0xaa84
    GP(Entry) prev;
    Color color;                          // +0xaa8c
    Color curColor;                       // +0xaa9c
    char padaaac[8];
    S32 showCursor;                       // +0xaab4
    S32 centre;                           // +0xaab8
    S32 xaabc;
    S32 columns;                          // +0xaac0
    F32 spacing;                          // +0xaac4
    F32 offset;                           // +0xaac8
    S32 shadow;                           // +0xaacc
    U8 shadowAlpha;                       // +0xaad0
    S8 shadowX, shadowY;
    char xaad3;
    F32 rowHeight;                        // +0xaad4
    F32 xaad8;
    F32 pivot;                            // +0xaadc
    F32 xaae0;
    S32 minRows;                          // +0xaae4
    F32 left, right, upper, lower;        // +0xaae8
};
extern "C" {
void fn_802CE0D4(Page* page);
float fn_802D8510(void* w);
float fn_802DBEA0(void* w);
float fn_802DBF10(void* w);
void fn_802D309C(void* w, float x, float y);
void fn_802D8B30(void* w, float x, float y);
float fn_802D8B28(void* w);
void fn_802D3004(void* w, float x, float y);
void fn_802D3130(void* w, float x, float y);
int fn_802CC6C0(List* list);
Entry* fn_802CC668(List* list);
void fn_802C8710(void* w, int a, int b);
void fn_802C8724(void* w, int a);
void fn_802C871C(void* w, int a);
void fn_802D3494(void* w, float a, float b, float c, float d);
void fn_802D8A88(void* w, float v);
void fn_802D8ADC(void* w, float v);
void fn_802D3ED8(void* w, int a, int b, int c, int d);
int fn_802C7500(void* p);
void fn_802D32EC(void* w, float a, float b, float c, float d);
void fn_802D8B10(void* w, float v);
void fn_802D8550(void* w, Extent* out);
void fn_802D2230(void* w, void* w2);
void fn_802D3818(void* w, int idx, float x, float y);
void fn_802D31FC(void* w, float x, float y);
void fn_802D9E60(void* w);
}
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
static inline int Bits(const F32* p) { return *(const S32*)p; }
// Lays out the scrolling list page: computes the margins and the visible height, clamps and scrolls the window so that
// the selected entry is visible, positions every entry's widgets (hiding those outside the window, spreading them over
// columns), then places the footer.
extern "C" void fn_802CF6E8(Page* o)
{
    fn_802CE0D4(o);
    if (!o->cur) o->SelectFirst();
    float titleH = fn_802D8510(&o->header);
    float left = o->left;
    float right = o->right;
    float upper = o->upper;
    float lower = o->lower;
    if (Bits(left) == 0) left = fn_802DBEA0(o->frame);
    if (Bits(right) == 0) right = fn_802DBEA0(o->frame);
    if (Bits(upper) == 0) upper = fn_802DBF10(o->frame);
    if (Bits(upper) < Bits(titleH)) upper = titleH;
    if (Bits(lower) == 0) {
        lower = fn_802DBF10(o->frame);
        float h = o->footer.h;
        if (Bits(lower) < Bits(h)) lower = h;
    }
    float width = o->w - left - right;
    float height = o->h - upper - lower;
    fn_802D309C(&o->title, 0.5f, 0.5f);
    float x = left;
    fn_802D8B30(&o->title, 0.0f, height);
    float rowH = o->rowHeight;
    float textH = fn_802D8510(&o->title);
    int n = fn_802CC6C0(&o->list);
    float listH = rowH * (float)n;
    o->bar.x60 = 0.0f;
    if (Bits(textH) > 0) {
        if (!(textH <= height)) textH = height;
        float rest = height - listH;
        if (!(textH >= rest)) textH = rest;
    }
    listH = height - textH;
    if (n > 0) {
        int rows = o->minRows;
        if (n < rows) rows = n;
        float minH = rowH * (float)rows;
        if (!(listH >= minH)) {
            listH = minH;
            textH = height - listH;
        }
    }
    fn_802D309C(&o->title, fn_802D8B28(&o->title), 0.5f);
    fn_802D3004(&o->title, o->w * 0.5f, textH * 0.5f + upper);
    if (n > 0) {
        if (Bits(textH) == 0) {
            listH = rowH * (float)n;
            if (!(listH <= height)) listH = height;
        }
        int visible = (int)(listH / rowH);
        listH = (float)visible * rowH;
        int sel = o->cur->Index();
        int top = o->top;
        int bottom = o->bottom;
        if (sel < top) top = sel;
        else if (sel > bottom) top = sel - visible + 1;
        if (o->centre) top = sel - visible / 2;
        else if (top < 0) top = 0;
        bottom = top + visible - 1;
        o->top = top;
        o->bottom = bottom;
        float y = o->h - lower - listH + rowH * 0.5f;
        if (Bits(textH) == 0) y = height * 0.5f + upper - listH * 0.5f + rowH * 0.5f;
        if (top != 0 || bottom != n - 1) {
            o->bar.h = listH;
            o->bar.y = y - rowH * 0.5f;
            fn_802C8710(&o->bar, 0, n - 1);
            fn_802C8724(&o->bar, sel);
            fn_802D3494(&o->bar, 1.0f, 1.0f, 1.0f, 0.4f);
            fn_802C871C(&o->bar, bottom - top);
        }
        Entry* item = fn_802CC668(&o->list);
        if (top < 0) y -= rowH * (float)top;
        y += o->offset;
        if (n < o->columns) o->columns = n;
        int perColumn = n / o->columns;
        int row = -1;
        float y0 = y;
        int extra = n % o->columns;
        float columnW = width / (float)o->columns + 20.0f;
        if (o->columns > 1) x = 0.0f;
        for (int i = 0; i < n; i++) {
            if (i < top || i > bottom) {
                fn_802D3494(&item->text, 1.0f, 1.0f, 1.0f, 0.0f);
                for (int k = 0; k < 2; k++) item->icons[k].SetTint(1.0f, 1.0f, 1.0f, 0.0f);
            } else {
                if (o->columns > 1) {
                    row++;
                    o->pivot = 0.0f;
                    int more;
                    if (extra > 0) more = 1; else more = 0;
                    if (row >= perColumn + more) {
                        row = 0;
                        extra--;
                        y = y0;
                        x += columnW;
                    }
                }
                float next = y + rowH;
                fn_802D3494(&item->text, 1.0f, 1.0f, 1.0f, 1.0f);
                for (int k = 0; k < 2; k++) item->icons[k].SetTint(1.0f, 1.0f, 1.0f, 1.0f);
                fn_802D309C(&item->text, o->pivot, 0.5f);
                fn_802D8A88(&item->text, rowH);
                fn_802D8ADC(&item->text, o->xaad8);
                fn_802D3ED8(&item->text, o->shadow, o->shadowAlpha, o->shadowX, o->shadowY);
                if (item->text.tex && !fn_802C7500(&item->text.tex->state))
                    fn_802D32EC(&item->text, o->color.r, o->color.g, o->color.b, o->color.a);
                fn_802D8B10(&item->text, o->xaae0);
                fn_802D8B30(&item->text, width, 0.0f);
                fn_802D3004(&item->text, width * o->pivot + x, y);
                if (item->icons[0].image) {
                    Extent e;
                    fn_802D8550(&item->text, &e);
                    int count = 0;
                    for (int k = 0; k < 2; k++)
                        if (item->icons[k].image) count++;
                    if (count > 0) {
                        for (int k = 0; k < count; k++) {
                            item->icons[k].SetPivot(0.5f, 0.5f);
                            item->icons[k].SetSize(e.h, e.h);
                            item->icons[k].SetBlend(1, 0xff, 2, 2);
                            item->icons[k].SetPos(e.x - e.h * 0.5f - (float)(count - 1) * e.h + e.h * (float)k, e.y + e.h * 0.5f);
                            item->icons[k].Update();
                        }
                    }
                }
                if (item == o->cur) {
                    Extent e;
                    fn_802D8550(&item->text, &e);
                    if (Bits(&o->curColor.a) && item->text.tex && !fn_802C7500(&item->text.tex->state))
                        fn_802D32EC(&item->text, o->curColor.r, o->curColor.g, o->curColor.b, o->curColor.a);
                    fn_802D2230(&item->text, &o->cursor);
                    if (o->showCursor) {
                        float w = width - 12.0f;
                        if (o->columns > 1) {
                            fn_802D3004(&o->cursor, x, 0.0f);
                            fn_802D3130(&o->cursor, columnW, e.h * 0.55f);
                        } else {
                            fn_802D3004(&o->cursor, x, 0.0f);
                            fn_802D3130(&o->cursor, w, e.h * 0.55f);
                        }
                        float edge = -(x + 12.0f + left + right) * 0.5f;
                        fn_802D3818(&o->cursor, 0, edge, o->cursor.h * -0.28f);
                        fn_802D3818(&o->cursor, 1, 0.0f, o->cursor.h * -0.28f);
                        fn_802D3818(&o->cursor, 2, 0.0f, o->cursor.h * 0.28f);
                        fn_802D3818(&o->cursor, 3, edge, o->cursor.h * 0.28f);
                        for (int k = 0; k < 2; k++)
                            if (item->icons[k].image) fn_802D31FC(&o->cursor, -item->icons[k].w, 0.0f);
                    }
                }
                y = next + o->spacing;
            }
            item = item->Next();
        }
    }
    fn_802D9E60(o->grid);
    fn_802D3130(&o->footer, width, lower);
    fn_802D309C(&o->footer, 0.5f, 0.5f);
    fn_802D3004(&o->footer, o->w * 0.5f, o->h - lower * 0.5f);
}
