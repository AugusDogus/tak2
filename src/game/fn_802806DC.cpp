#include "port/types.h"
#include "math/vec.h"
struct P { S32 w0; GP(void) a[2]; char padp[8]; S32 i14, i18; char pad[0x20 - 0x1c]; char name[0x14]; };
struct Mtx44 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct O {
    char pad0;
    U8 b1;
    U16 h2;
    char pad[0x10 - 4];
    Mtx44 m;
    Vec3f v50;
    F32 f5c;
    Vec3f v60;
    Vec3f v6c;
    S32 i78;
    char pad2[0x8c - 0x7c];
    F32 f8c;
    S32 i90;
    GP(P) p94;
};
extern "C" {
void* memset(void*, int, unsigned);
char* fn_80191044(char*, const char*, int);
}
extern "C" void fn_802806DC(O* o, P* p) {
    memset(o, 0, 0xb0);
    memset(p, 0, 0x40);
    o->p94 = p;
    o->b1 = 0x20;
    o->i78 = 0;
    o->m.SetIdentity();
    o->h2 = 0;
    o->p94->w0 = 0;
    for (int i = 0; i < 2; i++)
        o->p94->a[i] = 0;
    o->f8c = 1.0f;
    fn_80191044(o->p94->name, "MeshList Dummy", 0x14);
    o->p94->i14 = 0;
    o->p94->i18 = 0;
    Zero(o->v50);
    o->f5c = 0.0f;
    Zero(o->v60);
    Zero(o->v6c);
    o->i90 = 0;
}
