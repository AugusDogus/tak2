#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) { x = a; y = b; z = c; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
    V3 operator*(const V3& o) const { return V3(x * o.x, y * o.y, z * o.z); }
};
struct OB { char pad[0x30]; VS8(a) VS3(b) virtual void S11(int); VS8(c) virtual void S20(); };
struct O : OB {
    char pad2[0x21c - 0x34];
    S32 scaled, flat, i224, i228;
    char pad3[0x2c4 - 0x22c];
    V3 size, base;
    char pad4[0x2e8 - 0x2dc];
    V3 v2e8, v2f4;
    const V3& Size() const { return size; }
};
extern "C" void fn_80208090(O*);
inline int AnyNot(const V3& v) { return v.x != 1.0f || v.y != 1.0f || v.z != 1.0f; }
extern "C" void fn_8020679C(O* o, V3* d)
{
    o->size = *d * o->base;
    o->scaled = AnyNot(o->size);
    o->flat = o->Size().x == 0.0f || o->Size().y == 0.0f || o->Size().z == 0.0f;
    o->S11(o->flat);
    o->v2e8.Zero();
    o->v2f4.Zero();
    o->i224 = 0;
    o->i228 = 0;
    fn_80208090(o);
    o->S20();
}
