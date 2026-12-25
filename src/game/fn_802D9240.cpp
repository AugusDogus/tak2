// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=3,a1+0x1b0=0,a1+0x1b8=0x41200000,a1+0x1a4=0x40a00000 PPC_FEWVALS=4
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=3,a1+0x1b0=1,a1+0x1b8=0x41200000,a1+0x1a4=0x40a00000 PPC_FEWVALS=4
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=3,a1+0x1b0=2,a1+0x1b8=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=1,a1+0x1b0=0,a1+0x1b8=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=5,a1+0x1b0=0,a1+0x1b8=0x3f800000,a1+0x1a4=0x40000000 PPC_RETF=V=3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x114=1,a1+0x1a0=2,a1+0x1b0=0,a1+0x1b8=0x3f800000 PPC_RETF=V=30.0
// ppcdiff-run: PPC_POKE=a1+0x114=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern U32 lbl_803D5268[];               // frame time in ms
void fn_802D2A60(void*);
}
struct Widget {
    char pad[0x198];
    VS8(a) VS8(b) VS1(c)
    virtual void SetHeight(float h);                 // 17
    VS1(d)
    virtual void SetPos(float x, float y);           // 19
    virtual void GetPos(F32* x, F32* y);             // 20
    VS8(e) VS8(f) VS8(g) VS8(h)
    virtual void Hide();                             // 53
    VS8(i) VS3(j)
    virtual float Height();                          // 65
};
struct Line : Widget { char pad19c[0x1ec - 0x19c]; };
struct List {
    GP(Widget) parent;
    char pad4[0x110];
    S32 visible;                         // +0x114
    char pad118[0x84];
    GP(Line) lines;                      // +0x19c
    S32 count;                           // +0x1a0
    F32 scroll;                          // +0x1a4
    F32 speed;                           // +0x1a8 per second
    char pad1ac[4];
    S32 mode;                            // +0x1b0 0 = scroll if too long, 1 = always, 2 = one block sideways
    char pad1b4[4];
    F32 lineHeight;                      // +0x1b8
};
// Update of a scrolling line list: the parent's height gives the number of lines that fit; with more room than lines
// the parent is resized. The scroll offset advances while the lines do not fit or mode > 0, else it is 0. Mode 2
// moves the single block left by the offset; otherwise each line is placed, or hidden when outside the parent.
extern "C" void fn_802D9240(List* s)
{
    fn_802D2A60(s);
    if (s->visible == 0) return;
    float h = s->parent->Height();
    float n = h / s->lineHeight;
    if (!(n <= (float)s->count)) s->parent->SetHeight(n * s->lineHeight);
    float off;
    if (n < (float)s->count || s->mode > 0) {
        float dt = (float)lbl_803D5268[0] * 0.001f;
        off = s->speed * dt + s->scroll;
    } else
        off = 0.0f;
    s->scroll = off;
    if (s->mode == 2) {
        F32 x, y;
        s->lines->GetPos(&x, &y);
        float nx = x - s->scroll; s->lines->SetPos(nx, 0.0f);
        return;
    }
    for (int i = 0; i < s->count; i++) {
        float y = s->lineHeight * (float)i - s->scroll;
        if (y < 0.0f || !(y <= h)) s->lines[i].Hide();
        else s->lines[i].SetPos(0.0f, y);
    }
}
