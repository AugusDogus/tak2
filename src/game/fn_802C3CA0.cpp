#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const U32 lbl_80406FD8;
}
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    S32 hits, busy;
    void At(float s, Vec3f& out) const { out = start + dir * s; }
    void End()
    {
        busy = 0;
        switch (flags & lbl_80406FD8) {
        case 0x10: { float a = t1; float b = t; t = a; t1 = b; break; }
        case 0x20: { float a = t0; float b = t; t = a; t0 = b; break; }
        }
    }
};
struct O { char pad[0x5c]; Ray ray; Vec3f end; };
extern "C" void fn_802C3CA0(O* o)
{
    o->ray.End();
    o->ray.At(o->ray.t, o->end);
}
