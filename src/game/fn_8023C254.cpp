#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct M3 { F32 m[9]; };
struct M4 {
    F32 m[16];
    void Set(const M3& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = 0.0f;
        m[4] = o.m[3]; m[5] = o.m[4]; m[6] = o.m[5]; m[7] = 0.0f;
        m[8] = o.m[6]; m[9] = o.m[7]; m[10] = o.m[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
    void SetTrans(const V3& v) { m[12] = v.x; m[13] = v.y; m[14] = v.z; }
};
struct Node { char d[0x10]; M4 m10; };
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS5(f2)
    virtual void s21();
};
struct Ob2 : Ob { V3 v34; M3 m40; char pad[0x80 - 0x64]; GP(Node) p80; };
extern "C" void fn_8023C254(Ob2* o) {
    o->p80->m10.Set(o->m40);
    o->p80->m10.SetTrans(o->v34);
    o->s21();
}
