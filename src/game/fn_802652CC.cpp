#include "port/types.h"
#include "game/vtab.h"
extern "C" { float fn_802656B0(void* p); extern const F32 lbl_80381D60[]; }
struct Sub { F32 f; S32 p4; VS1(f0) virtual void s1(float f); };
struct SubD : Sub { S32 x; F32 g; };
struct O { char pad[0xc]; S32 s; };
extern "C" void AmbientMixer__BeginFadeIn(O* o, unsigned n, float f1) {
    SubD* s = (SubD*)((char*)o + 0x10);
    s->s1((float)n * lbl_80381D60[0]);
    s->f = f1;
    s->g = fn_802656B0((char*)o + 0x38);
    o->s = 1;
}
