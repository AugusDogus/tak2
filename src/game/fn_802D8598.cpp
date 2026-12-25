#include "port/types.h"
extern "C" {
void memcpy(void*, const void*, ...);
int EffectHandle__Release(char*);                 // destroy sprite
void fn_802D21F8(void*);                 // invalidate parents
}
struct Glyph { GP(char) sprite; char pad[0x98]; };   // 0x9c
struct TextWidget { char pad[0x1d8]; GP(Glyph) glyphs; S32 nGlyphs; };
// Resize the glyph array to n (kept when it already holds n..n+7).
extern "C" void fn_802D8598(TextWidget* w, int n)
{
    if (!n) return;
    if (w->glyphs && w->nGlyphs >= n && w->nGlyphs < n + 8) return;
    Glyph* g = (Glyph*)new char[n * sizeof(Glyph)];
    if (!g) return;
    if (n >= w->nGlyphs) {
        if (w->glyphs) memcpy(g, w->glyphs, w->nGlyphs * sizeof(Glyph));
        for (int i = w->nGlyphs; i < n; i++) g[i].sprite = 0;
    } else {
        memcpy(g, w->glyphs, n * sizeof(Glyph));
        for (int i = n; i < w->nGlyphs; i++)
            if (w->glyphs[i].sprite) EffectHandle__Release(w->glyphs[i].sprite);
    }
    if (w->glyphs) delete[] (char*)w->glyphs;
    w->glyphs = g;
    w->nGlyphs = n;
    fn_802D21F8(w);
}
