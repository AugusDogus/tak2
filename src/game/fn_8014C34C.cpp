#include "port/types.h"
struct Cfg { char p0[8]; F32 f8, fc, f10, f14, f18, f1c, f20; };
struct Cfg2 { char p0[0xc]; F32 fc; };
static inline bool IsZero(float f, const float& ref)
{
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Obj {
    char p0[8];
    GP(Cfg) cfg;
    GP(Cfg2) cfg2;
    char p10[0x9c];
    F32 fac;
    char pb0[8];
    char walk[0x25c];
    char ride[0x2b8];
    F32 f5cc, f5d0, f5d4, f5d8, f5dc;
    float Num() const { return f5d4; }
};
extern "C" void fn_8014B248(char*);
extern "C" void fn_80123C28(char*);
extern "C" void fn_8014C34C(Obj* p)
{
    p->f5cc = p->cfg->f14 * p->cfg->f14;
    p->f5d0 = p->f5cc * (p->cfg->fc - p->cfg->f8) / (p->cfg->f10 - p->cfg->fc);
    p->f5d4 = 2.0f * p->cfg->f18 * p->cfg->f14;
    p->fac = 1.0f / p->cfg->f1c;
    if (!IsZero(p->cfg->f20, p->Num())) {
        float r = p->f5d4 / p->cfg->f20;
        p->f5dc = r * r;
    } else p->f5dc = 3.39e38f;
    float m = p->cfg2->fc * p->cfg2->fc;
    if (!(p->f5dc >= m)) p->f5d8 = m;
    else p->f5d8 = p->f5dc;
    fn_8014B248(p->walk);
    fn_80123C28(p->ride);
}
