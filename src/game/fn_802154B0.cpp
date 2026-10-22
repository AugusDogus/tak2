#include "port/types.h"
extern "C" const float lbl_8037F01C[]; extern "C" const float lbl_8037F020[];
struct V { F32 x, y, z; };
extern "C" void fn_80215534(void* o, V a, V b);
extern "C" void fn_802154B0(void* o, V* v) {
    V t;
    t.x = lbl_8037F01C[0];
    t.y = lbl_8037F020[0];
    t.z = lbl_8037F01C[0];
    fn_80215534(o, *v, t);
}
