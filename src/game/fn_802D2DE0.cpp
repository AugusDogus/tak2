#include "port/types.h"
struct Frame { U16 x0, x2, x, y, x8, w, h, n; };   // 0x10; n (in the first) = frame count - 1
struct TexSet { char pad[0x24]; U32 count; S32 nFrames; char pad2c[4]; GP(Frame) frames; };
struct Rec;
struct Sprite { char pad[0x10]; GP(TexSet) tex; GP(Rec) set; U32 idx; S32 w, h; };
extern "C" {
extern char lbl_80384FE0[];              // "1000"
TexSet* dblFindSection(int, const char*, Rec*, int);   // find entry
unsigned short fn_802B7F44(TexSet*, int);    // texture id of entry
int TexBind__TestFlags(unsigned short, int);    // texture flag set
int TexBind__GetWidth(unsigned short);         // width
int TexBind__GetHeight(unsigned short);         // height
}
// Sprite texture: image idx of the set (0x12345678 = none, 64x64); size from the image (swapped
// when rotated) or from the frame rectangles.
extern "C" void Sphere__SetTexture(Sprite* s, Rec* set, unsigned idx)
{
    if (set) {
        if (s->set != set) {
            s->tex = dblFindSection(0x82, lbl_80384FE0, set, 0);
            if (!s->tex) s->tex = dblFindSection(0x86, lbl_80384FE0, set, 0);
        }
    }
    if (!set) {
        s->tex = 0;
        s->set = 0;
        s->idx = 0;
    }
    TexSet* t = s->tex;
    if (!t) return;
    if (idx != 0x12345678) idx %= t->count;
    if (s->set == set && s->idx == idx) return;
    int h = 0;
    s->set = set;
    s->idx = idx;
    int w = 0;
    s->w = h;
    s->h = h;
    if (idx == 0x12345678) {
        s->w = 0x40;
        s->h = 0x40;
        return;
    }
    if (!t->nFrames) {
        unsigned short id = fn_802B7F44(t, idx);
        if (TexBind__TestFlags(id, 8)) {
            s->w = TexBind__GetHeight(id);
            s->h = TexBind__GetWidth(id);
        } else {
            s->w = TexBind__GetWidth(id);
            s->h = TexBind__GetHeight(id);
        }
        return;
    }
    Frame* f = (Frame*)((idx << 4) + (int)t->frames);
    for (int k = 0; k <= f->n; k++) {
        short x = f[k].w + f[k].x;
        short y = f[k].h + f[k].y;
        if (w < x) w = x;
        if (h < y) h = y;
    }
    s->w = w;
    s->h = h;
}
