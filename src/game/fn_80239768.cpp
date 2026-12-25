#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=0,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xfffe
struct V2 { F32 x, y; void Set(float a, float b) { x = a; y = b; } };
struct V3 { F32 x, y, z; void Set(float a, float b, float c) { x = a; y = b; z = c; } };
extern "C" {
extern V3 lbl_803D570C[4];   // unit quad corners
extern V2 lbl_803D573C[4];   // unit quad texture coordinates
}
// Static initialisation of the unit quad tables (priority 0xffff).
extern "C" void fn_80239768(int init, int prio)
{
    if (prio == 0xffff && init) {
        V3* p = lbl_803D570C;
        p->Set(0.0f, 0.0f, 0.0f); p++;
        p->Set(1.0f, 0.0f, 0.0f); p++;
        p->Set(1.0f, 1.0f, 0.0f); p++;
        p->Set(0.0f, 1.0f, 0.0f);
        V2* t = lbl_803D573C;
        t->Set(0.0f, 0.0f); t++;
        t->Set(1.0f, 0.0f); t++;
        t->Set(1.0f, 1.0f); t++;
        t->Set(0.0f, 1.0f);
    }
}
