#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
struct E {
    U32 id;
    char pad[0x4c - 4];
    U32 k4c;
    Vec3f v50;
    F32 f5c;
    char pad2[0x110 - 0x60];
void SetDir(const Vec3f& v) { k4c = 0xfafafafa; f5c = v.Length(); v50 = v; NormFast(v50); }
};
struct Mgr { char pad[0x430]; GP(E) entries; };
extern "C" Mgr lbl_803D62B4;
extern "C" int fn_80294DC4(unsigned id, Vec3f* v)
{
    E* e = &lbl_803D62B4.entries[id >> 16];
    if (e->id != id) return 0;
e->SetDir(*v);
    return 1;
}
