#include "port/types.h"
extern "C" const float lbl_8037F020[];
struct V { F32 x, y, z; };
extern "C" void fn_80215534(void* o, V a, V b);
static inline void Inline1(V& t) { t.y = lbl_8037F020[0]; t.z = 0.0f; }
extern "C" void fn_802154B0(void* o, V* v) {
    V t;
    t.x = 0.0f;
    Inline1(t);
    fn_80215534(o, *v, t);
}
