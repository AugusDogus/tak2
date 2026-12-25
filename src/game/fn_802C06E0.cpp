#include "port/types.h"
struct Tex {
    GP(char) image;                      // +0x00
    GP(char) tlut;                       // +0x04
    S32 imageSize;                       // +0x08
    S32 tlutSize;                        // +0x0c
    S32 tmem[2];                         // +0x10
    S32 tlutMem[2];                      // +0x18
    S32 tlutEntries;                     // +0x20
    U8 mipmap, b25, b26, bias;           // +0x24
    S32 wrapS, wrapT;                    // +0x28
    S32 minFilter, magFilter, aniso;     // +0x30
    GP(char) texObj[8];                  // +0x3c display list per texture unit
    S32 objSize[8];                      // +0x5c
    S32 map[8];                          // +0x7c
    U16 width, height;                   // +0x9c
    U16 flagsA0;                         // +0xa0
    U16 owned;                           // +0xa2
    U8 edgeLod;                          // +0xa4
};
struct DLWriter { GP(char) start; GP(char) pos; GP(char) end; S32 pad; };
extern "C" {
extern GP(char) gGfxContext;
extern GP(DLWriter) __GDCurrentDL;
void* MemAlloc(int, int);
void MemDebugStub(void*);
void OSLockMutex(char*);
void OSUnlockMutex(char*);
void GDInitGDLObj(DLWriter*, void*, int);
void GDSetOverflowCallback(void (*)(void));
void fn_802C06D8(void);
void GDSetTexLookupMode(int, int, int, int, int, float, float, float, U8, U8, int);
void GDSetTexImgAttr(int, int, int, int);
void GDSetTexImgPtr(int, char*);
void TexBind__ComputeTmemCacheRegions(Tex*, int, S32*, S32*, S32*, S32*);
void GDSetTexCached(int, int, int, int, int);
void fn_802C0A80(int, S32*);
void GDSetTexTlut(int, int, int);
void GDLoadTlut(char*, int, int);
void GDSetTexCoordScale2(int, U16, U8, U8, U16, U8, U8);
void GDPadCurr32(void);
void GDFlushCurrToMem(void);
}
extern "C" void fn_802C06E0(Tex* o, int unit, int map)
{
    int size = 0x2d;
    if (o->flagsA0 & 2) size = 0x50;
    if (o->owned & 4) size *= 2;
    size = (size + 0x1f) & ~0x1f;
    char* buf = (char*)MemAlloc(size, 0x20);
    MemDebugStub(buf);
    OSLockMutex(gGfxContext + 0x5c);
    DLWriter w;
    GDInitGDLObj(&w, buf, size);
    __GDCurrentDL = &w;
    GDSetOverflowCallback(fn_802C06D8);
    S32 a, b, c, d;
    GDSetTexLookupMode(unit, o->wrapS, o->wrapT, o->minFilter, o->magFilter, 0.0f, (float)o->bias, 0.0f, 0, o->edgeLod, o->aniso);
    GDSetTexImgAttr(unit, o->width, o->height, o->tmem[0]);
    GDSetTexImgPtr(unit, o->image);
    TexBind__ComputeTmemCacheRegions(o, unit, &a, &b, &c, &d);
    GDSetTexCached(unit, a, b, c, d);
    if (o->flagsA0 & 2) {
        S32 tl;
        fn_802C0A80(unit, &tl);
        GDSetTexTlut(unit, tl, o->tlutMem[0]);
        GDLoadTlut(o->tlut, tl, o->tlutEntries);
    }
    if (o->owned & 4) {
        int u = unit + 1;
        GDSetTexLookupMode(u, o->wrapS, o->wrapT, o->minFilter, o->magFilter, 0.0f, (float)o->bias, 0.0f, 0, o->edgeLod, o->aniso);
        GDSetTexImgAttr(u, o->width, o->height, o->tmem[1]);
        if (o->flagsA0 & 2) GDSetTexImgPtr(u, o->image);
        else GDSetTexImgPtr(u, o->image + o->imageSize);
        TexBind__ComputeTmemCacheRegions(o, unit + 1, &a, &b, &c, &d);
        GDSetTexCached(u, a, b, c, d);
        if (o->flagsA0 & 2) {
            S32 tl;
            fn_802C0A80(unit + 1, &tl);
            GDSetTexTlut(u, tl, o->tlutMem[1]);
            GDLoadTlut(o->tlut + o->tlutSize, tl, o->tlutEntries);
        }
    }
    GDSetTexCoordScale2(map, o->width, o->mipmap == 1, 0, o->height, o->b25 == 1, 0);
    GDPadCurr32();
    GDFlushCurrToMem();
    int n = __GDCurrentDL->end - __GDCurrentDL->start;
    OSUnlockMutex(gGfxContext + 0x5c);
    o->texObj[unit] = buf;
    o->objSize[unit] = n;
}
