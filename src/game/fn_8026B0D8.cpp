#include "port/types.h"
#include "game/vtab.h"
extern "C" float fabsf(float);
struct Pr { F32 a, b; };
struct O {
    Pr tab[0x100];
    VS1(a)
    virtual int Begin();
    virtual int Next(void* a, void* b);
    virtual void End();
};
extern "C" const float lbl_80381F20[];
extern "C" float lbl_80381F24[];
extern "C" int fn_8026B0D8(O* o, int unused1, int unused2, F32* o1, F32* o2) {
    int ok = 1;
    *o1 = lbl_80381F20[0];
    *o2 = lbl_80381F20[0];
    if (!o->Begin()) return 1;
    float lim = lbl_80381F24[0];
    char buf[16];
    unsigned char idx;
    while (ok && o->Next(buf, &idx)) {
        *o1 = *o1 * *(F32*)((char*)o + (idx << 3));
        Pr* e = (Pr*)((char*)o + (idx << 3));
        *o2 = *o2 * e->b;
        ok = fabsf(*o1) >= lim;
    }
    o->End();
    return ok;
}
