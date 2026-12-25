#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0x34]; GP(char) model; };
extern "C" int CActor_GetBoneMatrix(char*, const char*, U8*);
extern "C" int fn_8023BEE0(Vec3f*, char*, int, const Vec3f*);
extern "C" Vec3f fn_8010099C(O* q) {
    U8 idx;
    CActor_GetBoneMatrix(q->model, "neck", &idx);
    Vec3f o(0.0f, 0.5f, 0.0f);
    Vec3f r;
    fn_8023BEE0(&r, q->model, idx, &o);
    return r;
}
