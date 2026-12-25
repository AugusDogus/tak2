#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const U32 lbl_80406FA4, lbl_80406FA8, lbl_80406FAC, lbl_80406FD0, lbl_80406FD8;
}
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    S32 hits, busy;
    int HasT0() const { int r = 1; if (!(flags & lbl_80406FA4)) r = 0; return r; }
    int HasT1() const { int r = 1; if (!(flags & lbl_80406FA8)) r = 0; return r; }
    void SetRange(U32 x, U32 m) { flags = (flags & ~m) | (x & m); }
    void SetT0(float v) { t0 = v; flags |= lbl_80406FA4 & lbl_80406FD0; }
    void SetT1(float v) { t1 = v; flags |= lbl_80406FA8 & lbl_80406FD0; }
    void Begin()
    {
        busy = 1;
        hits = 0;
        switch (flags & lbl_80406FD8) {
        case 0x10: t = t1; break;
        case 0x20: t = t0; break;
        }
    }
};
struct O { char pad[0x5c]; Ray ray; Vec3f end; };
extern "C" void fn_802C3394(O* o)
{
    Ray& r = o->ray;
    if (!(__builtin_fabsf((r.dir * r.dir).Ref().Sum()) >= 0.0000001f)) {
        r.dir.Set(0.0f, 0.0f, 1.0f);
        r.t0 = 0.0f;
        r.t1 = 0.0f;
        r.SetRange(lbl_80406FAC, lbl_80406FD0);
    }
    if (!r.HasT0()) r.SetT0(-40.0f);
    if (!r.HasT1()) r.SetT1(40.0f);
    r.Begin();
}
