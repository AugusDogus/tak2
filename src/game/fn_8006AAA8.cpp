#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40800000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=0
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3e800000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=5 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40000000,a1+0x404=0x40000000 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x7fc00000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=3
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3c23d70a,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3c23d70a,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3c23d70a,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3c23d70a,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3d4ccccd,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3d4ccccd,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3d4ccccd,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3d4ccccd,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3df5c28f,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3df5c28f,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3df5c28f,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3df5c28f,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3e800000,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3e800000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3e800000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3e800000,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f000000,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f000000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f000000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f000000,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f800000,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f800000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f800000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x3f800000,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40000000,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40000000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40000000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40000000,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40800000,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40800000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40800000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x40800000,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x41000000,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x41000000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x41000000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x41000000,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x42c80000,a1+0x404=0x40000000,0x803D5298=0,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x42c80000,a1+0x404=0x40000000,0x803D5298=1,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x42c80000,a1+0x404=0x40000000,0x803D5298=2,0x803D529C=2
// ppcdiff-run: PPC_POKE=a1+0x3fc=0x42c80000,a1+0x404=0x40000000,0x803D5298=3,0x803D529C=2
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Game clock: tick rate (+0x28) is halved (mode 1) or doubled (mode 2) `count` times; mode 0 is
// the base rate, mode 3 normal speed. +0x34/+0x38 are a blend factor and its complement.
struct Clock { char pad[0x28]; F32 rate; char pad2[8]; F32 blend; F32 rest; S32 mode; S32 count; };
extern "C" Clock lbl_803D525C;

static inline void Undo(Clock* c)
{
    switch (c->mode) {
    case 0:
        c->rate = 0.017f;
        break;
    case 1:
        for (int i = 0; i < c->count; i++) c->rate = c->rate + c->rate;
        break;
    case 2:
        if (c->count > 0) {
            float r = c->rate;
            for (int i = 0; i < c->count; i++) r *= 0.5f;
            c->rate = r;
        }
        break;
    }
}
static inline void Slow(Clock* c, int n)
{
    Undo(c);
    c->mode = 1;
    c->count = n;
    float r = c->rate;
    for (int i = 0; i < n; i++) r *= 0.5f;
    c->rate = r;
}
static inline void Fast(Clock* c, int n)
{
    Undo(c);
    c->mode = 2;
    c->count = n;
    float r = c->rate;
    for (int i = 0; i < n; i++) r = r + r;
    c->rate = r;
}

// Apply a requested game speed (+0x3fc, current +0x404): snap to a power of two between 1/16 and
// 16 (or pause below 1/32) and set the clock accordingly; then apply a requested blend factor
// (+0x400, current +0x408) clamped to [0, 1] (owns its literals).
extern "C" void fn_8006AAA8(char* o)
{
    float s = F(float, o, 0x3fc);
    if (s != F(float, o, 0x404)) {
        Clock* c = &lbl_803D525C;
        float v;
        if (s < 0.03125f) {
            Undo(c);
            c->mode = 0;
            c->rate = 0.0f;
            v = 0.0f;
        } else if (s < 0.09375f) { Slow(c, 4); v = 0.0626f; }
        else if (s < 0.1875f) { Slow(c, 3); v = 0.125f; }
        else if (s < 0.375f) { Slow(c, 2); v = 0.25f; }
        else if (s < 0.75f) { Slow(c, 1); v = 0.5f; }
        else if (s < 1.5f) { Undo(c); c->mode = 3; v = 1.0f; }
        else if (s < 3.0f) { Fast(c, 1); v = 2.0f; }
        else if (s < 6.0f) { Fast(c, 2); v = 4.0f; }
        else if (s < 12.0f) { Fast(c, 3); v = 8.0f; }
        else { Fast(c, 4); v = 16.0f; }
        F(float, o, 0x404) = v;
        F(float, o, 0x3fc) = F(float, o, 0x404);
    }
    float b = F(float, o, 0x400);
    if (b == F(float, o, 0x408)) return;
    Clock* c = &lbl_803D525C;
    if (b > 1.0f) c->blend = 1.0f;
    else if (b < 0.0f) c->blend = 0.0f;
    else c->blend = b;
    c->rest = 1.0f - c->blend;
    F(float, o, 0x400) = c->blend;
    F(float, o, 0x408) = c->blend;
}
