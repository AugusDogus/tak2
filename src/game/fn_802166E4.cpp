#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
struct Pad {
    char p0[0x4c]; S32 swap; char p50[0x9c - 0x50]; F32 axes[4]; char pac[0xdc - 0xac]; S32 on;
    float Axis(int i) { if (on) return axes[i]; return 0.0f; }
};
struct Mgr { VS8(a) VS2(b) virtual Pad* GetPad(int port); };
extern "C" GP(Mgr) lbl_804055C4;
extern "C" float fn_8018C860(float, float);   // powf
struct Input { char p0[0x10]; S32 port; };
static inline int Bad(float f) { return (*(int*)&f & 0x7f800000) == 0x7f800000; }   // infinite or not a number
inline float WithSign(float v, float s) { if (s < 0.0f) v = -v; return v; }
inline float WithOppositeSign(float v, float s) { if (s >= 0.0f) v = -v; return v; }
// out a2=1 a3=1 a4=1 a5=1 a6=1
// Reads the four stick axes with a response curve; one flag moves the first value to e.
extern "C" void fn_802166E4(Input* t, F32* a, F32* b, F32* e, F32* c, F32* d)
{
    Pad* p = lbl_804055C4->GetPad(t->port);
    *a = fn_8018C860(p->Axis(3) * 0.8f, 2.0f);
    *a = WithSign(*a, p->Axis(3));
    *b = fn_8018C860(p->Axis(2) * 0.8f, 2.0f);
    *b = WithOppositeSign(*b, p->Axis(2));
    *c = p->Axis(1);
    *d = -p->Axis(0);
    if (p->swap) {
        *e = *a;
        *a = 0.0f;
    } else {
        *e = 0.0f;
    }
    if (Bad(*a)) *a = 0.0f;
    if (Bad(*b)) *b = 0.0f;
    if (Bad(*c)) *c = 0.0f;
    if (Bad(*d)) *d = 0.0f;
}
