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
extern GP(char) lbl_804058E4;
extern GP(DLWriter) lbl_80406308;
void* fn_801BA0CC(int, int);
void fn_801BADE8(void*);
void fn_8019DD60(char*);
void fn_8019DE3C(char*);
void fn_80324848(DLWriter*, void*, int);
void fn_803249B4(void (*)(void));
void fn_802C06D8(void);
void fn_803267BC(int, int, int, int, int, float, float, float, U8, U8, int);
void fn_80326A10(int, int, int, int);
void fn_80326B10(int, char*);
void fn_802C0A08(Tex*, int, S32*, S32*, S32*, S32*);
void fn_80326BF8(int, int, int, int, int);
void fn_802C0A80(int, S32*);
void fn_80326DFC(int, int, int);
void fn_8032717C(char*, int, int);
void fn_80326EEC(int, U16, U8, U8, U16, U8, U8);
void fn_8032488C(void);
void fn_80324860(void);
}
extern "C" void fn_802C06E0(Tex* o, int unit, int map)
{
    int size = 0x2d;
    if (o->flagsA0 & 2) size = 0x50;
    if (o->owned & 4) size *= 2;
    size = (size + 0x1f) & ~0x1f;
    char* buf = (char*)fn_801BA0CC(size, 0x20);
    fn_801BADE8(buf);
    fn_8019DD60(lbl_804058E4 + 0x5c);
    DLWriter w;
    fn_80324848(&w, buf, size);
    lbl_80406308 = &w;
    fn_803249B4(fn_802C06D8);
    S32 a, b, c, d;
    fn_803267BC(unit, o->wrapS, o->wrapT, o->minFilter, o->magFilter, 0.0f, (float)o->bias, 0.0f, 0, o->edgeLod, o->aniso);
    fn_80326A10(unit, o->width, o->height, o->tmem[0]);
    fn_80326B10(unit, o->image);
    fn_802C0A08(o, unit, &a, &b, &c, &d);
    fn_80326BF8(unit, a, b, c, d);
    if (o->flagsA0 & 2) {
        S32 tl;
        fn_802C0A80(unit, &tl);
        fn_80326DFC(unit, tl, o->tlutMem[0]);
        fn_8032717C(o->tlut, tl, o->tlutEntries);
    }
    if (o->owned & 4) {
        int u = unit + 1;
        fn_803267BC(u, o->wrapS, o->wrapT, o->minFilter, o->magFilter, 0.0f, (float)o->bias, 0.0f, 0, o->edgeLod, o->aniso);
        fn_80326A10(u, o->width, o->height, o->tmem[1]);
        if (o->flagsA0 & 2) fn_80326B10(u, o->image);
        else fn_80326B10(u, o->image + o->imageSize);
        fn_802C0A08(o, unit + 1, &a, &b, &c, &d);
        fn_80326BF8(u, a, b, c, d);
        if (o->flagsA0 & 2) {
            S32 tl;
            fn_802C0A80(unit + 1, &tl);
            fn_80326DFC(u, tl, o->tlutMem[1]);
            fn_8032717C(o->tlut + o->tlutSize, tl, o->tlutEntries);
        }
    }
    fn_80326EEC(map, o->width, o->mipmap == 1, 0, o->height, o->b25 == 1, 0);
    fn_8032488C();
    fn_80324860();
    int n = lbl_80406308->end - lbl_80406308->start;
    fn_8019DE3C(lbl_804058E4 + 0x5c);
    o->texObj[unit] = buf;
    o->objSize[unit] = n;
}
