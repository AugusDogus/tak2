#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O { char pad[0xb0]; S32 mode; char pad1[4]; U16 col; S16 pad2; V3 v; };
extern "C" void fn_8023C32C(O*);
static inline float Min1(float a) { if (!(a <= 1.0f)) a = 1.0f; return a; }
extern "C" void fn_8023C384(O* o, int mode)
{
    switch (mode) {
    case 0:
        break;
    case 4:
        break;
    case 1:
    case 3:
        switch (o->mode) {
        case 0:
            fn_8023C32C(o);
            break;
        case 2:
            o->v.x = Min1(o->v.x);
            o->v.y = Min1(o->v.y);
            o->v.z = Min1(o->v.z);
            o->col = ((int)(o->v.x * 31.0f) & 31) | (((int)(o->v.y * 63.0f) & 63) << 5) | (((int)(o->v.z * 31.0f) & 31) << 11);
            break;
        }
        break;
    case 2:
        switch (o->mode) {
        case 0:
            fn_8023C32C(o);
            break;
        case 1:
        case 3:
        case 4:
            o->v.x = (float)(o->col & 31) * (1.0f / 31.0f);
            o->v.y = (float)((o->col >> 5) & 63) * (1.0f / 63.0f);
            o->v.z = (float)(o->col >> 11) * (1.0f / 31.0f);
            break;
        }
        break;
    }
    o->mode = mode;
}
