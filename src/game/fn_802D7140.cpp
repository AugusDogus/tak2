#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct Vec3f { F32 x, y, z; };
struct UV { F32 u, v; };
struct Mtx44 { F32 m[4][4]; };
struct GlyphBox { S16 u0, v0, u1, v1; S32 a, b, c, d, e; };        // font file record, 0x1c
struct GlyphF { F32 u0, v0, u1, v1; F32 lsb, bearingY, rsb, d, advance; };   // 0x24
struct Font {
    GP(char) tex;                           // +0x00 texture set
    S32 texId;                           // +0x04
    F32 w, h;
    GlyphBox box[256];                   // +0x10
    S32 extra[5];
    GlyphF g[256];                       // +0x1c24
    F32 ascent;                        // +0x4024
    F32 x4028[3];
    F32 descent;                       // +0x4034
};
// One quad of a glyph: 4 vertices of (x, y, colour as 4 float bit patterns, u, v).
struct GVert { F32 x, y; F32 a, r, g, b; F32 u, v; };
struct Glyph {
    S32 sprite;                          // +0x00
    GVert v[4];                          // +0x04
    F32 penX;                          // +0x84
    F32 lineTop;                       // +0x88
    F32 right;                         // +0x8c
    F32 x90;
    S32 index;                           // +0x94 character index
    unsigned char ch;                    // +0x98
    unsigned char lineStart;             // +0x99
};
struct Corner { F32 r, g, b, a, u, v; };   // 0x20 apart from +0x78
struct Listener;
struct TextWidget;
struct ListenerV {
    virtual void s0();
    virtual void Layout(float left, float right, float top, float bottom, int n, Glyph* g);
};
struct TextWidget {
    GP(TextWidget) parent;                  // +0x00
    char pad04[0x38];
    F32 pivotX, pivotY;                // +0x3c
    char pad44[0xc];
    F32 col[4];                        // +0x50 a, r, g, b
    F32 mul[4];                        // +0x60
    char pad70[8];
    char cornerData[0x78];               // +0x78
    char padf0[0x24];
    S32 visible;                         // +0x114
    S32 shadow;                          // +0x118
    unsigned char shadowAlpha;           // +0x11c
    signed char shadowDX, shadowDY;      // +0x11d
    char pad11f;
    Mtx44 world;                         // +0x120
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
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_80405934, lbl_80405938; // virtual screen size (0 = real)
extern S32 lbl_803A9380[];               // screen width, height
int fn_802D6940(char*);                  // string length
int fn_802D68E8(char*, int);             // character i (signed char)
extern F32 lbl_80385410[], lbl_80385434[];   // 0.0f, 1.0f
float fn_802C8148(Font*);                // ascent
float fn_802C8150(Font*);                // descent
Mtx44* fn_8000FBA0(Mtx44*, const Mtx44*);   // copy
int fn_8029F1D4(char*);                  // select sprite texture set
int fn_802D4B74(TextWidget*);            // draw depth
int fn_8029F2E4(int, int, unsigned short, int, Vec3f*, UV*, void*, int);   // (7th: 4 RGBA corners)   // create sprite
void fn_8029F578(int, int, unsigned short, int, Vec3f*, UV*, void*);   // set sprite quad (last: 4 RGBA corners)  // in a5=12 a6=8 a7=4
void fn_8029F8F0(int);
void fn_8029F92C(int);                   // hide sprite
void fn_8029F9D8(int);                   // destroy sprite
int fn_8029F760(int, U32*, void*, void*, void*);   // sprite buffers (out: flags, Vec3f* quad, UV* uvs, RGBA bytes; void* for the host converter)  // out a2=1 a3=1 a4=1 a5=1
}
static inline int Bits(float f) { return *(int*)&f; }
static inline int IsNaN(float f) { return (Bits(f) & 0x7fffffff) > 0x7f800000; }
static inline Corner* C(TextWidget* w, int k) { return (Corner*)(w->cornerData + k * 0x20); }
// Colour of corner k: channel * pre-scaled colour + 1.0 (the low byte of the bits is 0..255).
static inline void Colours(GVert* v, TextWidget* w, const float (&col)[4])   // host: col is a local host array
{
    for (int k = 0; k < 4; k++) {
        Corner* c = C(w, k);
        v[k].a = col[0] * c->a + 1.0f;
        v[k].r = col[1] * c->r + 1.0f;
        v[k].g = col[2] * c->g + 1.0f;
        v[k].b = col[3] * c->b + 1.0f;
    }
}
static inline void Quad(GVert* v, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1)
{
    v[0].x = x0; v[0].y = y0; v[0].u = u0; v[0].v = v0;
    v[1].x = x1; v[1].y = y0; v[1].u = u1; v[1].v = v0;
    v[2].x = x1; v[2].y = y1; v[2].u = u1; v[2].v = v1;
    v[3].x = x0; v[3].y = y1; v[3].u = u0; v[3].v = v1;
}
// TextWidget::Layout: lay out the text (word wrap at wrapWidth, fixed or proportional advance,
// subdivided glyph quads, justification, pivot, size limits), then create/update one sprite per
// quad (plus drop-shadow sprites). measure: only fill bounds (left, top, right, bottom, w, h).
extern "C" void fn_802D7140(TextWidget* w, int measure, F32* bounds)
{
    if (measure && !bounds) return;
    if (bounds) {
        bounds[5] = 0.0f;
        bounds[0] = 0.0f;
        bounds[1] = 0.0f;
        bounds[2] = 0.0f;
        bounds[3] = 0.0f;
        bounds[4] = 0.0f;
    }
    Font* font = F(Font*, w, 0x19c);
    if (!font || !font->tex) return;
    float col[4];
    col[0] = w->col[0];
    col[1] = w->col[1];
    col[2] = w->col[2];
    col[3] = w->col[3];
    for (TextWidget* p = w; p; p = p->parent) {
        col[0] *= p->mul[0];
        col[1] *= p->mul[1];
        col[2] *= p->mul[2];
        col[3] *= p->mul[3];
    }
    if (!(w->visible && col[0] != 0.0f) && !bounds) {
        w->Hidden();
        return;
    }
    char* text = (char*)w + 0x1a0;
    int len = fn_802D6940(text);
    int sub = F(int, w, 0x1d0);
    int n = len * sub * sub;
    w->ReserveGlyphs(n);
    float penY = 0.0f;
    Glyph* G = F(Glyph*, w, 0x1d8);
    float penX = F(float, w, 0x1cc);
    float prevY0 = penY;
    float asc = fn_802C8148(font);
    float desc = fn_802C8150(font);
    float gap = F(float, w, 0x1bc);
    float lh = F(float, w, 0x1ac);
    if (lh == penY) lh = 32.0f;
    const float k = 3.039836883544922e-05f;  // 255 / 2^23
    col[1] *= k;
    col[2] *= k;
    col[3] *= k;
    col[0] *= k;
    float scale = lh / asc;
    float curLineH = penY;
    float maxX = curLineH;
    float charW;
    float rsb = curLineH;
    if (!(__builtin_fabsf(F(float, w, 0x1b4)) < 1.0000000116860974e-07f)) charW = rsb;
    int lineStart = 1;
    int brk = 0;
    int lastBreak = 0;
    float u0 = 0, v0 = 0, u1 = 0, v1 = 0;
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)fn_802D68E8(text, i);
        if (!measure) {
            GlyphF& g = font->g[c];
            v1 = g.v1;
            u0 = g.u0;
            v0 = g.v0;
            u1 = g.u1;
        }
        float sp = F(float, w, 0x1b4);
        float lsb, by;
        if (!(__builtin_fabsf(sp) >= 1.0000000116860974e-07f)) {
            GlyphF& g = font->g[c];
            charW = g.advance;
            lsb = g.lsb;
            by = g.bearingY;
            rsb = g.rsb;
        } else {                             // fixed cell: centre the glyph
            GlyphF& g = font->g[c];
            by = g.bearingY;
            lsb = (sp - g.rsb) * 0.5f;
            rsb = sp - lsb;
        }
        GlyphBox& b = font->box[c];
        float gw = (float)(b.u1 - b.u0);
        float gh = (float)(b.v1 - b.v0);
        if (c == 0xae) {
            gw *= 1.3f;
            gh *= 1.3f;
        }
        float h = gh * scale;
        float wrap = F(float, w, 0x1c0);
        float x90 = prevY0 + h;
        float startX = penX;
        float right = rsb * scale + penX;
        float x0 = lsb * scale + penX;
        float y0 = (penY + by) * scale;
        prevY0 = y0;
        float y1 = y0 + h;
        float x1 = gw * scale + x0;
        float lineTop = penY * scale;
        penX = x0;
        // past the wrap width: !(x1 <= wrap), which the original's cror test makes true for NaN
        int over = Bits(wrap) > 0 && (x1 > wrap || IsNaN(x1) || IsNaN(wrap));
        if (over && c > 0x20) {
            for (int j = i; j > lastBreak; j--) {
                if ((unsigned char)fn_802D68E8(text, j) <= 0x20) {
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
                int s = F(int, w, 0x1d0);
                if (s == 1) {
                    Glyph* g = &G[i];
                    Quad(g->v, x0, y0, x1, y1, u0, v0, u1, v1);
                    Colours(g->v, w, col);
                    g->lineStart = lineStart;
                    lineStart = 0;
                    g->penX = startX;
                    g->lineTop = lineTop;
                    g->right = right;
                    g->x90 = x90;
                    g->index = i;
                    g->ch = c;
                } else {
                    float step = 1.0f / (float)s;
                    float dx = x1 - x0, dy = y1 - y0, du = u1 - u0, dv = v1 - v0;
                    int q = i * s * s;
                    float t0 = 0.0f, t1 = step;
                    for (int r = 0; r < s; r++) {
                        float qy0 = dy * t0 + y0, qy1 = dy * t1 + y0;
                        float qv0 = dv * t0 + v0, qv1 = dv * t1 + v0;
                        float s0 = 0.0f, s1 = step;
                        for (int cI = 0; cI < s; cI++) {
                            Glyph* g = &G[q++];
                            Quad(g->v, dx * s0 + x0, qy0, dx * s1 + x0, qy1, du * s0 + u0, qv0, du * s1 + u0, qv1);
                            s0 += step;
                            s1 += step;
                            Colours(g->v, w, col);
                            g->lineStart = lineStart;
                            lineStart = 0;
                            g->penX = startX;
                            g->lineTop = lineTop;
                            g->right = right;
                            g->x90 = x90;
                            g->index = i;
                            g->ch = c;
                        }
                        t0 += step;
                        t1 += step;
                    }
                }
            }
            float nx = scale * (rsb + charW) + x0;
            curLineH = lh;
            if (Bits(maxX) < Bits(nx)) maxX = nx;
            float ls = F(float, w, 0x1b0) * 0.02083333395f;   // letter spacing in 1/48 of the line height
            penX = ls * lh + nx;
            if (c != '\n') continue;
        }
        // new line
        lineStart = 1;
        curLineH = 0.0f;
        penX = 0.0f;
        brk = 0;
        penY = penY + asc + desc + gap;
        if (lastBreak == i) lastBreak = i + 1;
        else lastBreak = i;
    }
    float totalH = penY * scale + curLineH;
    float offX = w->pivotX * maxX;
    float offY = w->pivotY * totalH;
    float sx = 1.0f, sy = 1.0f;
    float maxW = F(float, w, 0x1c4);
    if (!(maxX <= maxW) && maxW != 0.0f) sx = maxW / maxX;
    float maxH = F(float, w, 0x1c8);
    if (!(totalH <= maxH) && maxH != 0.0f) sy = maxH / totalH;
    if (Bits(F(float, w, 0x1b8)) && !measure) {     // justification
        for (int i = 0; i < n;) {
            float left = G[i].penX;
            float right = G[i].right;
            int j = i + 1;
            while (j < n && !G[j].lineStart) right = G[j++].right;
            float shift = (maxX - (right - left)) * F(float, w, 0x1b8);
            for (; i < j; i++)
                for (int v = 0; v < 4; v++) G[i].v[v].x += shift;
        }
    }
    if (Bits(offX) || Bits(offY)) {
        float th = totalH - offY;
        float tw = maxX - offX;
        if (!measure)
            for (int i = 0; i < n; i++)
                for (int v = 0; v < 4; v++) {
                    G[i].v[v].x -= offX;
                    G[i].v[v].y -= offY;
                }
        maxX = tw;
        totalH = th;
    }
    if (bounds) {
        bounds[0] = -offX;
        bounds[2] = maxX;
        bounds[1] = -offY;
        bounds[3] = totalH;
        bounds[4] = maxX - -offX;
        bounds[5] = totalH - -offY;
    }
    if (measure) return;
    float sw = lbl_80405934;
    float sh = lbl_80405938;
    if (sw == 0.0f) sw = (float)lbl_803A9380[0];
    if (sh == 0.0f) sh = (float)lbl_803A9380[1];
    Mtx44 M = w->world;
    float isw = 1.0f / sw;
    float ish = 1.0f / sh;
    {
        Mtx44 S;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) S.m[i][j] = lbl_80385410[0];   // multiplied out in full
        S.m[0][0] = isw;
        S.m[1][1] = ish;
        S.m[2][2] = lbl_80385434[0];
        S.m[3][3] = lbl_80385434[0];
        Mtx44 t;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 3; j++) {
                float v = M.m[i][0] * S.m[0][j] + M.m[i][1] * S.m[1][j] + M.m[i][2] * S.m[2][j];
                if (i == 3) v += S.m[3][j];
                t.m[i][j] = v;
            }
            t.m[i][3] = i == 3 ? 1.0f : 0.0f;
        }
        fn_8000FBA0(&M, &t);
    }
    fn_8029F1D4(font->tex);
    int depth = fn_802D4B74(w);
    if (F(int, w, 0x1d4)) {
        ListenerV* l = F(ListenerV*, w, 0x1e8);
        if (l) l->Layout(-offX, maxX, -offY, totalH, n, G);
    }
    Vec3f pos[4];
    UV uv[4];
    unsigned char rgba[4][4];   // passed bare (not rgba[0]) so the host build keeps it in guest memory
    int nG = F(int, w, 0x1dc);
    for (int i = 0; i < nG; i++) {
        Glyph* g = &G[i];
        for (int v = 0; v < 4; v++) {
            float x = g->v[v].x * sx;
            float y = g->v[v].y * sy;
            pos[v].x = x * M.m[0][0] + y * M.m[1][0] + M.m[3][0];
            pos[v].y = x * M.m[0][1] + y * M.m[1][1] + M.m[3][1];
            pos[v].z = x * M.m[0][2] + y * M.m[1][2] + M.m[3][2];
            uv[v].u = g->v[v].u;
            uv[v].v = g->v[v].v;
            rgba[v][0] = (unsigned char)Bits(g->v[v].r);
            rgba[v][1] = (unsigned char)Bits(g->v[v].g);
            rgba[v][2] = (unsigned char)Bits(g->v[v].b);
            rgba[v][3] = (unsigned char)Bits(g->v[v].a);
        }
        if (!G[i].sprite) {
            G[i].sprite = fn_8029F2E4(font->texId, 0, depth, 0, pos, uv, rgba, -1);
        } else {
            fn_8029F578(G[i].sprite, 0, depth, 0, pos, uv, rgba);
            fn_8029F8F0(G[i].sprite);
        }
        nG = F(int, w, 0x1dc);
    }
    for (int i = n; i < F(int, w, 0x1dc); i++)
        if (G[i].sprite) fn_8029F92C(G[i].sprite);
    if (!w->shadow) {
        w->Finish();
        return;
    }
    for (int v = 0; v < 4; v++) rgba[v][0] = rgba[v][1] = rgba[v][2] = 0;
    w->ReserveShadows(F(int, w, 0x1dc));
    S32* shadows = F(S32*, w, 0x1e0);
    for (int i = 0; i < F(int, w, 0x1dc); i++) {
        int s = G[i].sprite;
        if (!s) {
            if (shadows[i]) {
                fn_8029F9D8(shadows[i]);
                shadows[i] = s;
            }
            continue;
        }
        unsigned flags;
        Vec3f* q;
        UV* quv;
        unsigned char* qc;
        fn_8029F760(s, &flags, &q, &quv, &qc);
        if (flags & 0x40) {
            if (shadows[i]) {
                fn_8029F9D8(shadows[i]);
                shadows[i] = 0;
            }
            continue;
        }
        for (int v = 0; v < 4; v++) {
            pos[v].x = (float)w->shadowDX * isw + q[v].x;
            pos[v].y = (float)w->shadowDY * ish + q[v].y;
            pos[v].z = q[v].z;
            uv[v] = quv[v];
            rgba[v][3] = qc[v * 4 + 3] * w->shadowAlpha / 255;
        }
        if (!shadows[i]) {
            shadows[i] = fn_8029F2E4(font->texId, 0, depth - 1, 0, pos, uv, rgba, -1);
        } else {
            fn_8029F578(shadows[i], 0, depth - 1, 0, pos, uv, rgba);
            fn_8029F8F0(shadows[i]);
        }
    }
}
