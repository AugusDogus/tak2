#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_803D5278[];
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80405788;
float fn_8025BC04(char*);
float fn_8025BB94(char*);
void fn_8025BBB4(char*, float);
void fn_8025BB40(char*, float);
}
struct Game { char pad[0x3904]; U32 flags; F32 x; F32 y; };
// Animate the two volume fades (bits 0/3 fading down to x/y of full, then bits 2/5 back up) (owns its literals).
extern "C" void fn_8006D948(Game* g)
{
    if (g->flags == 0) return;
    float rate = lbl_803D5278[0];
    if (rate == 0.0f) return;
    if (g->flags & 0x1) {
        float s = F(float, lbl_80404EDC, 0x140);
        float d = (1.0f - g->x) * s;
        d = d + d;
        float v = fn_8025BC04(lbl_80405788) - d * rate;
        float lim = g->x * s;
        if (!(v > lim)) {
            v = lim;
            g->flags = (g->flags & ~1) | 2;
        }
        fn_8025BBB4(lbl_80405788, v);
    }
    if (g->flags & 0x8) {
        float s = F(float, lbl_80404EDC, 0x13c);
        float d = (1.0f - g->y) * s;
        d = d + d;
        float v = fn_8025BB94(lbl_80405788) - d * rate;
        float lim = g->y * s;
        if (!(v > lim)) {
            v = lim;
            g->flags = (g->flags & ~8) | 0x10;
        }
        fn_8025BB40(lbl_80405788, v);
    }
    if ((g->flags & 0x1b) && F(int, lbl_80405788, 0x14c) == 0) {
        if (g->flags & 0x3) g->flags = (g->flags & ~3) | 4;
        if (g->flags & 0x18) g->flags = (g->flags & ~0x18) | 0x20;
    }
    if (g->flags & 0x4) {
        float s = F(float, lbl_80404EDC, 0x140);
        float d = (1.0f - g->x) * s;
        d = d + d;
        float v = d * rate + fn_8025BC04(lbl_80405788);
        if (!(v < s)) {
            v = s;
            g->flags &= ~4;
        }
        fn_8025BBB4(lbl_80405788, v);
    }
    if (g->flags & 0x20) {
        float s = F(float, lbl_80404EDC, 0x13c);
        float d = (1.0f - g->y) * s;
        d = d + d;
        float v = d * rate + fn_8025BB94(lbl_80405788);
        if (!(v < s)) {
            v = s;
            g->flags &= ~0x20;
        }
        fn_8025BB40(lbl_80405788, v);
    }
}
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0x9,0x9270014c=1 PPC_RETF=fn_8025BC04=0.9,fn_8025BB94=0.9
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0x9,0x9270014c=1 PPC_RETF=fn_8025BC04=0.4,fn_8025BB94=0.4
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0x9,0x9270014c=0 PPC_RETF=fn_8025BC04=0.9,fn_8025BB94=0.9
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0x24,0x9270014c=0 PPC_RETF=fn_8025BC04=0.5,fn_8025BB94=0.5
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0x24,0x9270014c=0 PPC_RETF=fn_8025BC04=0.99,fn_8025BB94=0.99
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0x12,0x9270014c=0 PPC_RETF=fn_8025BC04=0.5,fn_8025BB94=0.5
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0x1,0x803D5278=0
// ppcdiff-run: PPC_POKE=0x803D5278=0x3d4ccccd,0x80404EDC=0x92300000,0x92300140=0x3f800000,0x9230013c=0x3f800000,0x80405788=0x92700000,a1+0x3908=0x3f000000,a1+0x390c=0x3f000000,a1+0x3904=0
