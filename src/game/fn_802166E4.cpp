#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Mgr { VS8(a) VS2(b) virtual char* Pad(void* p); };
extern "C" {
extern GP(Mgr) lbl_804055C4;
extern const F32 lbl_8037F188[];
extern const F32 lbl_8037F18C[];
extern const F32 lbl_8037F190[];
float fn_8018C860(float, float);
}
static inline int Bad(float f)
{
    union { float f; int i; } u;
    u.f = f;
    return (u.i & 0x7f800000) == 0x7f800000;
}
// out a2=1 a3=1 a4=1 a5=1 a6=1
extern "C" void fn_802166E4(char* t, F32* a, F32* b, F32* e, F32* c, F32* d)
{
    char* g = lbl_804055C4->Pad(F(void*, t, 0x10));
    *a = fn_8018C860((F(int, g, 0xdc) ? F(float, g, 0xa8) : lbl_8037F188[0]) * lbl_8037F18C[0], lbl_8037F190[0]);
    if (!((F(int, g, 0xdc) ? F(float, g, 0xa8) : lbl_8037F188[0]) >= lbl_8037F188[0]))
        *a = -*a;
    *b = fn_8018C860((F(int, g, 0xdc) ? F(float, g, 0xa4) : lbl_8037F188[0]) * lbl_8037F18C[0], lbl_8037F190[0]);
    if ((F(int, g, 0xdc) ? F(float, g, 0xa4) : lbl_8037F188[0]) >= lbl_8037F188[0])
        *b = -*b;
    *c = F(int, g, 0xdc) ? F(float, g, 0xa0) : lbl_8037F188[0];
    *d = -(F(int, g, 0xdc) ? F(float, g, 0x9c) : lbl_8037F188[0]);
    if (F(int, g, 0x4c)) {
        *e = *a;
        *a = lbl_8037F188[0];
    } else
        *e = lbl_8037F188[0];
    if (Bad(*a)) *a = lbl_8037F188[0];
    if (Bad(*b)) *b = lbl_8037F188[0];
    if (Bad(*c)) *c = lbl_8037F188[0];
    if (Bad(*d)) *d = lbl_8037F188[0];
}
