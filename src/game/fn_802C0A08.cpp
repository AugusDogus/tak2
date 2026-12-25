#include "port/types.h"
struct Tex {
    GP(char) image;                         // +0x00
    GP(char) tlut;                          // +0x04
    S32 imageSize;                       // +0x08
    S32 tlutSize;                        // +0x0c
    S32 gxFormat;                        // +0x10
    S32 tlutFormat;                      // +0x14
    S32 tlutKind;                        // +0x18
    S32 w1c;                             // +0x1c
    S32 tlutEntries;                     // +0x20
    unsigned char wrapS, wrapT, filter, levels;   // +0x24
    S32 clampS, clampT;                  // +0x28
    S32 minFilter, magFilter, w38;       // +0x30
    char pad3c[0x9c - 0x3c];
    U16 width, height;        // +0x9c
    U16 flagsA0;              // +0xa0
    U16 owned;                // +0xa2
    unsigned char aniso;                 // +0xa4
    char pada5[3];
};
// LOD parameters of mip level lod.
extern "C" void TexBind__ComputeTmemCacheRegions(Tex* t, int lod, S32* a, S32* b, S32* c, S32* d)
{
    *a = lod << 16;
    *b = 0;
    *c = 0;
    *d = 3;
    if (t->gxFormat == 6) {
        *c = (lod << 15) + 0x80000;
        *d = 0;
        return;
    }
    if (!t->levels) return;
    if (t->flagsA0 & 2) {
        *c = *a + 0x8000;
        *d = 0;
        return;
    }
    *c = (lod << 15) + 0x80000;
    *d = 0;
}
