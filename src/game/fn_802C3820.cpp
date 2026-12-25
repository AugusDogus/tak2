#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "math/vec.h"
extern "C" {
extern char lbl_80344EA0[], lbl_8037FE18[];
extern const U32 lbl_80406FD8, lbl_80406FE8, lbl_80406FEC, lbl_80406FF0, lbl_80406FF4, lbl_80406FF8;
}
struct RayBoxPair;
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(RayBoxPair) hits;
    S32 busy;
    void Begin()
    {
        busy = 1;
        hits = 0;
        switch (flags & lbl_80406FD8) {
        case 0x10: t = t1; break;
        case 0x20: t = t0; break;
        }
    }
    void End()
    {
        busy = 0;
        switch (flags & lbl_80406FD8) {
        case 0x10: { float a = t1; float b = t; t = a; t1 = b; break; }
        case 0x20: { float a = t0; float b = t; t = a; t0 = b; break; }
        }
    }
    void Unlink(RayBoxPair* p, RayBoxPair* next, float prev)
    {
        if (busy && p == hits) {
            hits = next;
            switch (flags & lbl_80406FD8) {
            case 0x10: t1 = prev; break;
            case 0x20: t0 = prev; break;
            case 0x30: t = prev; break;
            }
        }
    }
};
struct Obb { char pad[0x58]; };
struct ResultBase {
    S32 pool;
    S32 prev, self, end;
    GP(char) vt;
    ResultBase() { vt = lbl_80344EA0; pool = 0; }
    ~ResultBase() { vt = lbl_80344EA0; }
};
struct RayBoxPair;
extern "C" void fn_802250D8(RayBoxPair*);  // out a1=32
struct RayBoxPair : ResultBase {
    S32 kind;
    GP(Ray) ray;
    GP(Obb) box;
    U32 flags;
    S32 hit, in, out;
    S32 face0;          // entry box face and ray parameter
    F32 t0;
    S32 face1;          // exit
    F32 t1;
    Vec3f pt0, nrm0, pt1, nrm1;
    S32 linked;
    GP(RayBoxPair) next;
    F32 prevT;          // ray limit before this hit
    Vec3f point, normal;
    void Unlink() { if (linked) ray->Unlink(this, next, prevT); }
    RayBoxPair() { vt = lbl_8037FE18; kind = 1; ray = 0; box = 0; linked = 0; flags = 0; }
    ~RayBoxPair() { vt = lbl_8037FE18; Unlink(); }
    void Set(Ray* r, Obb* b) { Unlink(); box = b; linked = 0; flags = 0; ray = r; }
    int Test() { fn_802250D8(this); return hit; }
    int Test(Ray* r, Obb* b) { Set(r, b); return Test(); }
    RayBoxPair& operator=(const RayBoxPair& o)
    {
        ray = o.ray;
        box = o.box;
        flags = o.flags;
        if (flags & lbl_80406FE8) {
            hit = o.hit;
            in = o.in;
            out = o.out;
            face0 = o.face0;
            t0 = o.t0;
            face1 = o.face1;
            t1 = o.t1;
        }
        if (flags & lbl_80406FEC) pt0 = o.pt0;
        if (flags & lbl_80406FF0) nrm0 = o.nrm0;
        if (flags & lbl_80406FF4) pt1 = o.pt1;
        if (flags & lbl_80406FF8) nrm1 = o.nrm1;
        linked = 0;
        return *this;
    }
};
struct Part { S32 f0; Obb box; Obb* GetBox() { return &box; } };
struct BoxList {
    S32 f0;
    GP(Obb) bounds;
    GP(Part) parts;
    U32 count;
};
// Nearest hit of a ray with a list of boxes: index of the box or -1, the pair is copied to out.
extern "C" int fn_802C3820(BoxList* o, Ray* ray, RayBoxPair* out)
{
    RayBoxPair p;
    int best = -1;
    ray->Begin();
    p.Set(ray, o->bounds);
    if (p.Test()) {
        for (U32 i = 0; i < o->count; i++) {
            if (p.Test(ray, o->parts[i].GetBox())) {
                *out = p;
                best = i;
            }
        }
    }
    ray->End();
    return best;
}
