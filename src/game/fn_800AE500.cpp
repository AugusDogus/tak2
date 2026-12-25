#include "port/types.h"
#include "math/vec.h"
struct Box { Vec3f lo, hi; Vec3f Center() const { return (lo + hi) * 0.5f; } };
struct Obj { char p0[0x40c]; S32 kind; char p410[0x4a0 - 0x410]; Box box; };
extern "C" S32 lbl_804050A0;
extern "C" S8 lbl_803A1360[][6];
extern "C" GP(char) lbl_803A1378[];
extern "C" void fn_800AFCD8(char*);
extern "C" int Sound__Play3DWithSourceAndVolumePitch(char*, Vec3f*, float, float, int);
extern "C" void fn_800AE500(Obj* p)
{
    fn_800AFCD8((char*)p + 0x410);
    if (p->kind != -1) {
        Box* b = &p->box;
        Vec3f m = b->Center();
        Sound__Play3DWithSourceAndVolumePitch(lbl_803A1378[p->kind], &m, 1.0f, (float)lbl_803A1360[lbl_804050A0][p->kind], 0);
    }
}
