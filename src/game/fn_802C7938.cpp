#include "port/types.h"
struct Glyph { S16 u0, v0, u1, v1; S32 a, b, c, d, e; };          // file record, 0x1c
struct GlyphF { F32 u0, v0, u1, v1; F32 a, b, c, d, e; };        // 0x24
struct FontFile {
    Glyph glyphs[256];
    S32 a, b, c, d, e;
};
struct Font {
    GP(char) tex;
    S32 x4;
    F32 w, h;
    FontFile file;             // +0x10
    GlyphF out[256];           // +0x1c24
    F32 a, b, c, d, e;         // +0x4024
};
struct Stream { char data[0x20]; };
extern "C" {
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
static inline char* Bytes(S16& v) { return (char*)&v; }
static inline void Swap16(S16& x)
{
    S16 v = x;
    S16 r;
    char* s = Bytes(v);
    char* d = Bytes(r);
    d[0] = s[1];
    d[1] = s[0];
    x = r;
}
static inline void Swap32(S32& x)
{
    S32 v = x;
    S32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    x = r;
}
// Load font name: glyph table "<name>.fnt" (big-endian swapped) and texture "<name>.dbl";
// returns 1 when the texture was found, 0 otherwise (also when the table is missing).
extern "C" int fn_802C7938(Font* f, char* name)
{
    fn_802C8104(f);
    Stream s;
    fn_801BF4E4(&s);
    if (!fn_801BF63C(&s, fn_802D6284("%s.fnt", name), 0, 0)) {
        fn_801BF510(&s, 2);
        return 0;
    }
    FontFile* file = &f->file;
    fn_801BFBC8(&s, file, sizeof(FontFile));
    int ok = 0;
    fn_801BF868(&s);
    int i;
    for (i = 0; i < 256; i++) {
        Swap16(f->file.glyphs[i].u0);
        Swap16(f->file.glyphs[i].v0);
        Swap16(f->file.glyphs[i].u1);
        Swap16(f->file.glyphs[i].v1);
        Swap32(f->file.glyphs[i].a);
        Swap32(f->file.glyphs[i].b);
        Swap32(f->file.glyphs[i].c);
        Swap32(f->file.glyphs[i].d);
        Swap32(f->file.glyphs[i].e);
    }
    Swap32(file->a);
    Swap32(file->b);
    Swap32(file->c);
    Swap32(file->d);
    Swap32(file->e);
    f->tex = fn_80273AA0(fn_802D6284("%s.dbl", name), 0, 0);
    if (f->tex) {
        char* t = fn_80274F60(0x82, "1000", f->tex, 0);
        if (!t) t = fn_80274F60(0x86, "1000", f->tex, 0);
        if (t) {
            char* img = fn_802B7F44(t, 0);
            ok = 1;
            f->w = fn_802BFB58(img);
            f->h = fn_802BFBEC(img);
        }
    }
    // centre the digits on the width of '0'
    for (i = '0'; i <= '9'; i++) {
        int d = (f->file.glyphs['0'].c - f->file.glyphs[i].c) >> 1;
        f->file.glyphs[i].a += d;
        f->file.glyphs[i].e += d;
    }
    for (i = 0; i < 256; i++) {
        f->out[i].u0 = f->file.glyphs[i].u0 / f->w;
        f->out[i].u1 = f->file.glyphs[i].u1 / f->w;
        f->out[i].v0 = f->file.glyphs[i].v0 / f->h;
        f->out[i].v1 = f->file.glyphs[i].v1 / f->h;
        f->out[i].a = f->file.glyphs[i].a * (1.0f / 65536.0f);
        f->out[i].b = f->file.glyphs[i].b * (1.0f / 65536.0f);
        f->out[i].c = f->file.glyphs[i].c * (1.0f / 65536.0f);
        f->out[i].d = f->file.glyphs[i].d * (1.0f / 65536.0f);
        f->out[i].e = f->file.glyphs[i].e * (1.0f / 65536.0f);
    }
    f->x4 = 0;
    f->a = f->file.a * (1.0f / 65536.0f);
    f->b = f->file.b * (1.0f / 65536.0f);
    f->c = f->file.c * (1.0f / 65536.0f);
    f->d = f->file.d * (1.0f / 65536.0f);
    f->e = f->file.e * (1.0f / 65536.0f);
    fn_801BF510(&s, 2);
    return ok;
}
