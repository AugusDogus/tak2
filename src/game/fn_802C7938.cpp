#include "port/types.h"
struct Glyph { S16 u0, v0, u1, v1; S32 a, b, c, d, e; };          // file record, 0x1c
struct GlyphF { F32 u0, v0, u1, v1; F32 a, b, c, d, e; };        // 0x24
struct Font {
    GP(char) tex;
    S32 x4;
    F32 w, h;
    Glyph glyphs[256];         // +0x10
    S32 extra[5];              // +0x1c10
    GlyphF out[256];           // +0x1c24
    F32 extraF[5];           // +0x4024
};
struct Stream { char data[0x20]; };
extern "C" {
extern char lbl_80384FD0[];              // "%s.fnt"
extern char lbl_80384FD8[];              // "%s.dbl"
extern char lbl_80384FE0[];              // "1000"
void fn_802C8104(Font*);                 // release texture
char* fn_801BF4E4(Stream*);              // stream ctor
void fn_801BF510(Stream*, int);          // stream dtor
int fn_801BF63C(Stream*, const char*, int, int);   // open
int fn_801BFBC8(Stream*, void*, int);    // read
void fn_801BF868(Stream*);               // close
char* fn_802D6284(const char*, ...);     // sprintf to a rotating buffer
char* fn_80273AA0(char*, int, int);      // load texture set
char* fn_80274F60(int, const char*, char*, int);   // find entry
char* fn_802B7F44(char*, int);
unsigned fn_802BFB58(char*);             // width
unsigned fn_802BFBEC(char*);             // height
}
static inline short Swap16(short v)
{
    union { short s; char b[2]; } a, r;
    a.s = v;
    r.b[0] = a.b[1];
    r.b[1] = a.b[0];
    return r.s;
}
static inline int Swap32(int v)
{
    union { int i; char b[4]; } a, r;
    a.i = v;
    r.b[0] = a.b[3];
    r.b[1] = a.b[2];
    r.b[2] = a.b[1];
    r.b[3] = a.b[0];
    return r.i;
}
// Load font name: glyph table "<name>.fnt" (big-endian swapped) and texture "<name>.dbl";
// returns 1 when the texture was found, 0 otherwise (also when the table is missing).
extern "C" int fn_802C7938(Font* f, char* name)
{
    fn_802C8104(f);
    Stream s;
    fn_801BF4E4(&s);
    if (!fn_801BF63C(&s, fn_802D6284(lbl_80384FD0, name), 0, 0)) {
        fn_801BF510(&s, 2);
        return 0;
    }
    fn_801BFBC8(&s, f->glyphs, 0x1c14);
    int ok = 0;
    fn_801BF868(&s);
    for (int i = 0; i < 256; i++) {
        Glyph* g = &f->glyphs[i];
        g->u0 = Swap16(g->u0);
        g->v0 = Swap16(g->v0);
        g->u1 = Swap16(g->u1);
        g->v1 = Swap16(g->v1);
        g->a = Swap32(g->a);
        g->b = Swap32(g->b);
        g->c = Swap32(g->c);
        g->d = Swap32(g->d);
        g->e = Swap32(g->e);
    }
    for (int i = 0; i < 5; i++) f->extra[i] = Swap32(f->extra[i]);
    f->tex = fn_80273AA0(fn_802D6284(lbl_80384FD8, name), 0, 0);
    if (f->tex) {
        char* t = fn_80274F60(0x82, lbl_80384FE0, f->tex, 0);
        if (!t) t = fn_80274F60(0x86, lbl_80384FE0, f->tex, 0);
        if (t) {
            char* img = fn_802B7F44(t, 0);
            ok = 1;
            f->w = (float)fn_802BFB58(img);
            f->h = (float)fn_802BFBEC(img);
        }
    }
    // centre the digits on the width of '0'
    for (int i = '0'; i <= '9'; i++) {
        int d = (f->glyphs['0'].c - f->glyphs[i].c) >> 1;
        f->glyphs[i].a += d;
        f->glyphs[i].e += d;
    }
    const float k = 1.0f / 65536.0f;
    for (int i = 0; i < 256; i++) {
        Glyph* g = &f->glyphs[i];
        GlyphF* o = &f->out[i];
        o->u0 = (float)g->u0 / f->w;
        o->u1 = (float)g->u1 / f->w;
        o->v0 = (float)g->v0 / f->h;
        o->v1 = (float)g->v1 / f->h;
        o->a = (float)g->a * k;
        o->b = (float)g->b * k;
        o->c = (float)g->c * k;
        o->d = (float)g->d * k;
        o->e = (float)g->e * k;
    }
    f->x4 = 0;
    for (int i = 0; i < 5; i++) f->extraF[i] = (float)f->extra[i] * k;
    fn_801BF510(&s, 2);
    return ok;
}
