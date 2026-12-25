#include "port/types.h"
struct R { char pad[8]; S32 f8; char pad1[0x4c]; S32 f58; char pad2[0x20]; S32 f7c; char pad3[0x10]; S32 f90; char pad4[4]; };
struct R2 { char pad[0x18]; S32 h; };
extern "C" { extern GP(char) gEzInstances[]; }
extern "C" int EffectHandle__GetInfo(int h, S32* a, S32* b, S32* c, S32* d)
{
    char* base = gEzInstances[0] + ((unsigned)h >> 16) * 0x94;
    if (((R2*)base)->h != h) return 0;
    R* r = (R*)base;
    if (a) *a = r->f8;
    if (b) *b = r->f58;
    if (c) *c = r->f7c;
    if (d) *d = r->f90;
    return 1;
}
