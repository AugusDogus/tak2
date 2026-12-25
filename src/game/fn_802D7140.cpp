#include "port/types.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        Mtx44_Copy(this, &t);
    }
    // *this = *this * scale(x, y, z)
    void PostScale(float x, float y, float z)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(x, y, z);
        Mul(*this, s);
    }
};
struct UV {
    F32 u, v;
    UV() {}
    void SetU(float x) { u = x; }
    void SetV(float x) { v = x; }
};
struct GlyphBox { S16 u0, v0, u1, v1; S32 a, b, c, d, e; };        // font file record, 0x1c
struct GlyphF { F32 u0, v0, u1, v1; F32 lsb, bearingY, rsb, d, advance; };   // 0x24
struct Font {
    S32 tex;                           // +0x00 texture set
    S32 texId;                           // +0x04
    F32 w, h;
    GlyphBox box[256];                   // +0x10
    S32 extra[5];
    GlyphF g[256];                       // +0x1c24
    F32 ascent;                        // +0x4024
    F32 x4028[3];
    F32 descent;                       // +0x4034
};
// One corner of a glyph quad; the colour is kept as 4 float bit patterns.
struct GVert { F32 x, y; F32 a, r, g, b; F32 u, v; };
struct Glyph {
    S32 sprite;                          // +0x00
    GVert v[4];                          // +0x04
    F32 penX;                          // +0x84
    F32 lineTop;                       // +0x88
    F32 right;                         // +0x8c
    F32 x90;
    S32 index;                           // +0x94 character index
    U8 ch;                    // +0x98
    U8 lineStart;             // +0x99
};
struct Rgba { U8 r, g, b, a; };
struct Corner { F32 r, g, b, a, u, v, x18, x1c; };   // 0x20
struct ListenerV {
    virtual void s0();
    virtual void Layout(float left, float right, float top, float bottom, int n, Glyph* g);
};
// String object (vptr +0x8).
struct Text { S32 cap; GP(char) buf; GP(void) vt; };
struct Widget {
    GP(Widget) parent;                  // +0x00
    char pad04[0x38];
    F32 pivotX, pivotY;                // +0x3c
    char pad44[0xc];
    F32 col[4];                        // +0x50 a, r, g, b
    F32 mul[4];                        // +0x60
    char pad70[8];
    Corner corner[4];               // +0x78
    char padf8[0x114 - 0xf8];
    S32 visible;                         // +0x114
    S32 shadow;                          // +0x118
    U8 shadowAlpha;           // +0x11c
    S8 shadowDX, shadowDY;      // +0x11d
    char pad11f;
    M4 world;                         // +0x120
    char pad160[0x38];
    // vptr at +0x198
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void Hidden();   // +0x50
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void Finish();   // +0x2f0
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void ReserveGlyphs(int);   // +0x398
    virtual void s115();
    virtual void ReserveShadows(int);   // +0x3a8
};
struct TextWidget : Widget {
    GP(Font) font;                       // +0x19c
    Text text;                           // +0x1a0
    F32 lineH;                           // +0x1ac
    F32 spacing;                         // +0x1b0 letter spacing in 1/48 of the line height
    F32 cell;                            // +0x1b4 fixed cell width, 0 = proportional
    F32 justify;                         // +0x1b8
    F32 lineGap;                         // +0x1bc
    F32 wrap;                            // +0x1c0
    F32 maxW, maxH;                      // +0x1c4
    F32 indent;                          // +0x1cc
    S32 sub;                             // +0x1d0 each glyph is sub * sub quads
    S32 notify;                          // +0x1d4
    GP(Glyph) glyphs;                    // +0x1d8
    S32 nGlyphs;                         // +0x1dc
    GP(S32) shadows;                     // +0x1e0
    S32 nShadows;                        // +0x1e4
    GP(ListenerV) listener;              // +0x1e8
};
extern "C" {
extern F32 gScreenWidthOverride, gScreenHeightOverride; // virtual screen size (0 = real)
extern S32 gScreenWidth[];               // screen width, height
int fn_802D6940(Text*);                  // string length
int EzString__GetChar(Text*, int);             // character i
float fn_802C8148(Font*);                // ascent
float fn_802C8150(Font*);                // descent
int EffectHandle__SelectTextureSet(int);                  // select sprite texture set
int Sphere__GetAccumulatedLayer(Widget*);            // draw depth
int fn_8029F2E4(int, int, int, int, Vec3*, UV*, Rgba*, int);   // create sprite
int fn_8029F578(int, int, int, int, Vec3*, UV*, Rgba*);   // set sprite quad
int EffectHandle__ClearFrontPriority(int);
int EffectHandle__SetFrontPriority(int);                   // hide sprite
int EffectHandle__Release(int);                   // destroy sprite
int EffectHandle__GetInfo(int, U32*, GP(Vec3)*, GP(UV)*, GP(Rgba)*);   // sprite buffers
}
// The bits of a float as an integer: a cheap test of its sign and an ordered compare of positive values.
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
// TextWidget::Layout: lay out the text (word wrap at wrapWidth, fixed or proportional advance,
// subdivided glyph quads, justification, pivot, size limits), then create/update one sprite per
// quad (plus drop-shadow sprites). measure: only fill bounds (left, top, right, bottom, w, h).
extern "C" void fn_802D7140(TextWidget* w, int measure, F32* bounds)
{
    if (measure && !bounds) return;
    if (bounds) {
        bounds[0] = 0.0f;
        bounds[1] = 0.0f;
        bounds[2] = 0.0f;
        bounds[3] = 0.0f;
        bounds[4] = 0.0f;
        bounds[5] = 0.0f;
    }
    if (!w->font || !w->font->tex) return;
    float col[4];
    col[0] = w->col[0];
    col[1] = w->col[1];
    col[2] = w->col[2];
    col[3] = w->col[3];
    for (Widget* p = w; p; p = p->parent) {
        col[0] *= p->mul[0];
        col[1] *= p->mul[1];
        col[2] *= p->mul[2];
        col[3] *= p->mul[3];
    }
    if ((!w->visible || col[0] == 0.0f) && !bounds) {
        w->Hidden();
        return;
    }
    M4 M;
    Vec3 pos[4];
    UV uv[4];
    Rgba rgba[4];
    float maxX, charW, lh;
    int brk = 0;
    int len = fn_802D6940(&w->text);
    int lastBreak = 0;
    int n = len * w->sub * w->sub;
    w->ReserveGlyphs(n);
    float penY = 0.0f;
    float penX = w->indent;
    Glyph* G = w->glyphs;
    float y0 = 0.0f;
    float asc = fn_802C8148(w->font);
    float desc = fn_802C8150(w->font);
    float gap = w->lineGap;
    lh = w->lineH;
    if (lh == 0.0f) lh = 32.0f;
    const float k = 3.039836883544922e-05f;  // 255 / 2^23
    col[1] *= k;
    col[2] *= k;
    col[3] *= k;
    col[0] *= k;
    int lineStart = 1;
    float curLineH = 0.0f;
    float scale = lh / asc;
    float totalH = 0.0f;
    maxX = 0.0f;
    float rsb;
    if (!(__builtin_fabsf(w->cell) < 1.0000000116860974e-07f)) charW = 0.0f;
    float u0, v0, u1, v1;
    int i, j;
    for (i = 0; i < len; i++) {
        unsigned c = (U8)EzString__GetChar(&w->text, i);
        float eps = 1.0000000116860974e-07f;   // set at the top of the body, long before its use
        if (!measure) {
            u0 = w->font->g[c].u0;
            v0 = w->font->g[c].v0;
            u1 = w->font->g[c].u1;
            v1 = w->font->g[c].v1;
        }
        float lsb, by;
        if (!(__builtin_fabsf(w->cell) >= eps)) {
            lsb = w->font->g[c].lsb;
            by = w->font->g[c].bearingY;
            rsb = w->font->g[c].rsb;
            charW = w->font->g[c].advance;
        } else {                             // fixed cell: centre the glyph
            lsb = (w->cell - w->font->g[c].rsb) * 0.5f;
            by = w->font->g[c].bearingY;
            rsb = w->cell - lsb;
        }
        float gw = (float)(w->font->box[c].u1 - w->font->box[c].u0);
        float gh = (float)(w->font->box[c].v1 - w->font->box[c].v0);
        if (c == 0xae) {
            gw *= 1.3f;
            gh *= 1.3f;
        }
        float startX = penX;
        float right = rsb * scale + penX;
        float lineTop = penY * scale;
        float bottom = y0 + gh * scale;
        penX += lsb * scale;
        y0 = (penY + by) * scale;
        float x1 = gw * scale + penX;
        float y1 = y0 + gh * scale;
        if (Bits(w->wrap) > 0 && !(x1 <= w->wrap) && c > 0x20) {
            for (j = i; j > lastBreak; j--) {
                if ((U8)EzString__GetChar(&w->text, j) <= 0x20) {
                    lastBreak = j;
                    i = j;
                    brk = 1;
                }
            }
            if (!brk && i > lastBreak) {
                i--;
                brk = 1;
            }
        }
        if (!brk) {
            if (!measure) {
                if (!G) return;
                if (w->sub == 1) {
                    G[i].v[0].x = penX;
                    G[i].v[0].y = y0;
                    G[i].v[0].u = u0;
                    G[i].v[0].v = v0;
                    G[i].v[1].x = x1;
                    G[i].v[1].y = y0;
                    G[i].v[1].u = u1;
                    G[i].v[1].v = v0;
                    G[i].v[2].x = x1;
                    G[i].v[2].y = y1;
                    G[i].v[2].u = u1;
                    G[i].v[2].v = v1;
                    G[i].v[3].x = penX;
                    G[i].v[3].y = y1;
                    G[i].v[3].u = u0;
                    G[i].v[3].v = v1;
                    for (int k = 0; k < 4; k++) {
                        G[i].v[k].a = col[0] * w->corner[k].a + 1.0f;
                        G[i].v[k].r = col[1] * w->corner[k].r + 1.0f;
                        G[i].v[k].g = col[2] * w->corner[k].g + 1.0f;
                        G[i].v[k].b = col[3] * w->corner[k].b + 1.0f;
                    }
                    G[i].penX = startX;
                    G[i].lineTop = lineTop;
                    G[i].right = right;
                    G[i].x90 = bottom;
                    G[i].index = i;
                    G[i].ch = c;
                    G[i].lineStart = lineStart;
                    lineStart = 0;
                } else {
                    float step = 1.0f / (float)w->sub;
                    int q = i * w->sub * w->sub;
                    float dx = x1 - penX;
                    float dy = y1 - y0;
                    float du = u1 - u0;
                    float dv = v1 - v0;
                    float t0 = 0.0f, t1 = step;
                    for (int r = 0; r < w->sub; r++) {
                        float s0 = 0.0f, s1 = step;
                        for (int m = 0; m < w->sub; m++) {
                            G[q].v[0].x = dx * s0 + penX;
                            G[q].v[0].y = dy * t0 + y0;
                            G[q].v[0].u = du * s0 + u0;
                            G[q].v[0].v = dv * t0 + v0;
                            G[q].v[1].x = dx * s1 + penX;
                            G[q].v[1].y = dy * t0 + y0;
                            G[q].v[1].u = du * s1 + u0;
                            G[q].v[1].v = dv * t0 + v0;
                            G[q].v[2].x = dx * s1 + penX;
                            G[q].v[2].y = dy * t1 + y0;
                            G[q].v[2].u = du * s1 + u0;
                            G[q].v[2].v = dv * t1 + v0;
                            G[q].v[3].x = dx * s0 + penX;
                            G[q].v[3].y = dy * t1 + y0;
                            G[q].v[3].u = du * s0 + u0;
                            G[q].v[3].v = dv * t1 + v0;
                            for (int k = 0; k < 4; k++) {
                                G[q].v[k].a = col[0] * w->corner[k].a + 1.0f;
                                G[q].v[k].r = col[1] * w->corner[k].r + 1.0f;
                                G[q].v[k].g = col[2] * w->corner[k].g + 1.0f;
                                G[q].v[k].b = col[3] * w->corner[k].b + 1.0f;
                            }
                            G[q].penX = startX;
                            G[q].lineTop = lineTop;
                            G[q].right = right;
                            G[q].x90 = bottom;
                            G[q].index = i;
                            G[q].ch = c;
                            G[q].lineStart = lineStart;
                            lineStart = 0;
                            q++;
                            s0 += step;
                            s1 += step;
                        }
                        t0 += step;
                        t1 += step;
                    }
                }
            }
            curLineH = lh;
            x1 = scale * (rsb + charW) + penX;
            float ls = w->spacing * 0.02083333395f;
            penX = ls * lh + x1;
            if (Bits(maxX) < Bits(x1)) maxX = x1;
        }
        if (brk || c == '\n') {
            lineStart = 1;
            curLineH = 0.0f;
            penX = 0.0f;
            brk = 0;
            penY = penY + asc + desc + gap;
            if (lastBreak == i) lastBreak++;
            else lastBreak = i;
        }
    }
    totalH = penY * scale + curLineH;
    float offX = w->pivotX * maxX;
    float offY = w->pivotY * totalH;
    float sx = 1.0f;
    float sy = 1.0f;
    if (!(maxX <= w->maxW) && w->maxW != 0.0f) sx = w->maxW / maxX;
    if (!(totalH <= w->maxH) && w->maxH != 0.0f) sy = w->maxH / totalH;
    if (Bits(w->justify) && !measure) {
        for (i = 0; i < n;) {
            float left = G[i].penX;
            float right = G[i].right;
            int end;
            for (end = i + 1; end < n && !G[end].lineStart; end++) right = G[end].right;
            float shift = (maxX - (right - left)) * w->justify;
            for (j = i; j < end; j++) {
                G[j].v[0].x += shift;
                G[j].v[1].x += shift;
                G[j].v[2].x += shift;
                G[j].v[3].x += shift;
            }
            i = end;
        }
    }
    if (Bits(offX) || Bits(offY)) {
        if (!measure) {
            for (i = 0; i < n; i++) {
                for (j = 0; j < 4; j++) {
                    G[i].v[j].x -= offX;
                    G[i].v[j].y -= offY;
                }
            }
        }
        maxX -= offX;
        totalH -= offY;
    }
    if (bounds) {
        bounds[0] = -offX;
        bounds[1] = -offY;
        bounds[2] = maxX;
        bounds[3] = totalH;
        bounds[4] = maxX - bounds[0];
        bounds[5] = totalH - bounds[1];
    }
    if (measure) return;
    float isw = gScreenWidthOverride;
    float ish = gScreenHeightOverride;
    if (isw == 0.0f) isw = (float)gScreenWidth[0];
    if (ish == 0.0f) ish = (float)gScreenWidth[1];
    M = w->world;
    isw = 1.0f / isw;
    ish = 1.0f / ish;
    M.PostScale(isw, ish, 1.0f);
    EffectHandle__SelectTextureSet(w->font->tex);
    int depth = Sphere__GetAccumulatedLayer(w);
    if (w->notify && w->listener) w->listener->Layout(-offX, maxX, -offY, totalH, n, G);
    for (i = 0; i < w->nGlyphs; i++) {
        for (j = 0; j < 4; j++) {
            float x = G[i].v[j].x * sx;
            float y = G[i].v[j].y * sy;
            pos[j] = Vec3(x * M.m[0][0] + y * M.m[1][0] + M.m[3][0],
                          x * M.m[0][1] + y * M.m[1][1] + M.m[3][1],
                          x * M.m[0][2] + y * M.m[1][2] + M.m[3][2]);
            uv[j].SetU(G[i].v[j].u);
            uv[j].SetV(G[i].v[j].v);
            rgba[j].r = Bits(G[i].v[j].r);
            rgba[j].g = Bits(G[i].v[j].g);
            rgba[j].b = Bits(G[i].v[j].b);
            rgba[j].a = Bits(G[i].v[j].a);
        }
        if (!G[i].sprite) {
            G[i].sprite = fn_8029F2E4(w->font->texId, 0, (U16)depth, 0, pos, uv, rgba, -1);
        } else {
            fn_8029F578(G[i].sprite, 0, (U16)depth, 0, pos, uv, rgba);
            EffectHandle__ClearFrontPriority(G[i].sprite);
        }
    }
    for (i = n; i < w->nGlyphs; i++)
        if (G[i].sprite) EffectHandle__SetFrontPriority(G[i].sprite);
    if (!w->shadow) {
        w->Finish();
        return;
    }
    rgba[0].r = rgba[0].g = rgba[0].b = 0;
    rgba[1].r = rgba[1].g = rgba[1].b = 0;
    rgba[2].r = rgba[2].g = rgba[2].b = 0;
    rgba[3].r = rgba[3].g = rgba[3].b = 0;
    w->ReserveShadows(w->nGlyphs);
    S32* shadows = w->shadows;
    for (i = 0; i < w->nGlyphs; i++) {
        int s = G[i].sprite;
        if (!s) {
            if (shadows[i]) {
                EffectHandle__Release(shadows[i]);
                shadows[i] = 0;
            }
            continue;
        }
        U32 flags;
        GP(Vec3) q;
        GP(UV) quv;
        GP(Rgba) qc;
        EffectHandle__GetInfo(s, &flags, &q, &quv, &qc);
        if (flags & 0x40) {
            if (shadows[i]) {
                EffectHandle__Release(shadows[i]);
                shadows[i] = 0;
            }
            continue;
        }
        for (j = 0; j < 4; j++) {
            pos[j].Set((float)w->shadowDX * isw + q[j].x, (float)w->shadowDY * ish + q[j].y, q[j].z);
            uv[j].SetU(quv[j].u);
            uv[j].SetV(quv[j].v);
            rgba[j].a = qc[j].a * w->shadowAlpha / 255;
        }
        if (!shadows[i]) {
            shadows[i] = fn_8029F2E4(w->font->texId, 0, (U16)(depth - 1), 0, pos, uv, rgba, -1);
        } else {
            fn_8029F578(shadows[i], 0, (U16)(depth - 1), 0, pos, uv, rgba);
            EffectHandle__ClearFrontPriority(shadows[i]);
        }
    }
}
