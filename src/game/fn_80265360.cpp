#include "port/types.h"
#include "game/vtab.h"
extern "C" { float fn_802656B8(void* p); extern const F32 lbl_80381D70[]; }
struct Sub { char d[8]; VS1(f0) virtual void s1(float f); };
struct O { char pad[0xc]; S32 s; char pad2[0x10]; F32 f; };
extern "C" void AmbientMixer__BeginFadeOut(O* o, unsigned n) {
    Sub* s = (Sub*)((char*)o + 0x24);
    s->s1((float)n * lbl_80381D70[0]);
    o->f = fn_802656B8((char*)o + 0x38);
    o->s = 3;
}
