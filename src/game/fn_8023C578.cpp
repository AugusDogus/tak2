#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O { char pad[0xb8]; U16 col; S16 pad2; V3 v; };
extern "C" void fn_8023C810(O*);
// Sets the tint from a 5:6:5 colour; each channel is brightened by 1.25 and clamped to 0..1.
extern "C" void fn_8023C578(O* o, U16 c)
{
    if (c != o->col) {
        V3 t;
        t.x = (float)(c & 31) * (1.0f / 31.0f);
        t.y = (float)((c >> 5) & 63) * (1.0f / 63.0f);
        t.z = (float)(c >> 11) * (1.0f / 31.0f);
        o->col = c;
        if (!(t.x >= 0.0f)) t.x = 0.0f;
        else if (!(t.x <= 0.8f)) t.x = 1.0f;
        else t.x *= 1.25f;
        if (!(t.y >= 0.0f)) t.y = 0.0f;
        else if (!(t.y <= 0.8f)) t.y = 1.0f;
        else t.y *= 1.25f;
        if (!(t.z >= 0.0f)) t.z = 0.0f;
        else if (!(t.z <= 0.8f)) t.z = 1.0f;
        else t.z *= 1.25f;
        o->v = t;
        fn_8023C810(o);
    }
}
