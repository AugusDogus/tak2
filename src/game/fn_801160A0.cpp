// ppcdiff-run: PPC_RET=fn_802AB650=1
// ppcdiff-run: PPC_RET=fn_802AB650=0
// ppcdiff-run: PPC_RET=fn_802AB650=2
#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad[0x34]; Vec3f pos; char p40[0x40]; GP(char) model; };
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_802AB650(char*, int);
extern "C" int fn_8023B958(Obj*, const char*, U8*);
extern "C" Vec3f fn_8023BE98(Obj*, int);
extern "C" int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
extern "C" void fn_801160A0(Obj* p, int i)
{
    S32 own = 1;
    char* h = fn_802AB73C(p->model, i, &own);
    Vec3f v;
    switch (fn_802AB650(p->model, i)) {
    case 0:
    default:
        v = p->pos;
        break;
    case 1: {
        U8 b;
        fn_8023B958(p, "rattle", &b);
        v = fn_8023BE98(p, b);
        Vec3f& r = v;
        r.y = p->pos.y;
        break;
    }
    }
    fn_8028D774(h, &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    own = 0;
}
