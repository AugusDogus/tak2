#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ob { char pad[0x60]; VS8(a) virtual unsigned S8(); };   // unsigned: the original converts it with the unsigned magic double
struct SA { F32 f0, f4; VS2(a) virtual float S2(float); };
struct SB { F32 f0, f4; VS1(a) virtual void S1(float); };
struct SB2 : SB { char pad[4]; F32 f10; };
extern "C" {
extern const F32 lbl_80381B00[];
extern const F32 lbl_80381B04[];
}
extern "C" int fn_802602B8(char* o, float f31)
{
    if (F(int, o, 0x80) == 0)
        return 0;
    float v;
    if (F(int, o, 0x50) == 0) {
        unsigned n = F(Ob*, o, 0)->S8();
        SA* a = (SA*)(o + 0x54);
        float t = (float)n * lbl_80381B00[0] - a->f4;
        v = a->f0 * a->S2(t);
    } else if (F(int, o, 0x50) == 1) {
        unsigned n = F(Ob*, o, 0)->S8();
        SA* a = (SA*)(o + 0x68);
        float t = (float)n * lbl_80381B00[0] - a->f4;
        v = F(float, o, 0x68) * a->S2(t);
    } else
        v = lbl_80381B04[0];
    F(int, o, 0x50) = 1;
    SB2* b = (SB2*)(o + 0x68);
    b->f10 = f31;
    F(float, o, 0x68) = v;
    unsigned n = F(Ob*, o, 0)->S8();
    b->S1((float)n * lbl_80381B00[0]);
    return 1;
}
