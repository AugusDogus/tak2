#include "port/types.h"
#include "game/vtab.h"
extern "C" float lbl_80383A94[];
#define VEC_ONE lbl_80383A94[0]
#include "math/vec.h"
struct Blk { S32 w[13]; };
struct Slot { char a[4]; Blk b; U32 fl_dummy; };
extern "C" {
extern char lbl_803D6238[];
char* fn_8028B264(void* p);
void SList__PushFront(void* l, void* p);
void fn_802BA81C(void* p);
void SceneLights__RebuildCache(void);
}
extern "C" int fn_8028AD28(Blk* src)
{
    char* n = fn_8028B264(src);
    if (!n) return 0;
    SList__PushFront(lbl_803D6238, n);
    Blk* d = (Blk*)(n + 4);
    *d = *src;
    if (PORT_F(U32, n, 4) & 4) {
        Vec3f* v = (Vec3f*)(n + 8);
        float l = v->Length();
        *v *= VEC_ONE / l;
    }
    fn_802BA81C(n + 4);
    SceneLights__RebuildCache();
    return PORT_F(S32, n, 0x38);
}
