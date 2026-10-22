#include "port/types.h"
extern "C" {
int fn_80072790(void*);
int fn_80072840(void*);
int fn_80275BA0(void);
}
struct Gl { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual int Size(); };
extern "C" Gl* lbl_80404F64;
struct Layout { char pad[0x10]; S32 size[5]; S32 off0, off1, off2; S32 pad30[2]; S32 off3, off4; };
struct Rec { char pad[0x20]; GP(Layout) l; };
// Lay out the save record: five section sizes and their offsets; returns the total size.
extern "C" int fn_80071088(Rec* r)
{
    int z = 0;
    r->l->size[0] = lbl_80404F64->Size();
    r->l->off0 = z;
    r->l->size[1] = fn_80072790(r);
    r->l->off1 = r->l->off0 + r->l->size[0];
    r->l->size[2] = fn_80072840(r);
    r->l->off2 = r->l->off1 + r->l->size[1];
    r->l->size[3] = fn_80275BA0();
    r->l->off3 = r->l->size[2] + r->l->off2;
    r->l->size[4] = 0x50;
    r->l->off4 = r->l->size[3] + r->l->off3;
    return r->l->size[0] + r->l->size[1] + r->l->size[2] + r->l->size[3] + r->l->size[4];
}
