#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+8=0x00040000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+8=0x00240000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct Strip {
    char a[8]; U16 flags; char b[6]; GP(void) model; char c[3]; U8 bone; F32 insetA; F32 insetB; GP(Vec3f) from; GP(Vec3f) to;
};
extern "C" {
Vec3f fn_8023BE98(void*, int);   // the two ends of a bone
Vec3f fn_8023BF5C(void*, int);
void fn_802A3DD8(Strip*, float, Vec3f*);
}
static inline void AddY(Vec3f& v, float k) { v.y += k; }
static inline void SubY(Vec3f& v, float k) { v.y -= k; }
// Works out the two edge points of the ribbon for this frame and appends them.
extern "C" void fn_802A3A04(Strip* o, float dt)
{
    Vec3f seg[2];
    switch (o->flags & 3) {
    case 0:
        if (o->flags & 0x20) {
            seg[0] = fn_8023BE98(o->model, o->bone);
            seg[1] = fn_8023BF5C(o->model, o->bone);
        } else {
            seg[0] = fn_8023BF5C(o->model, o->bone);
            seg[1] = fn_8023BE98(o->model, o->bone);
        }
        if (o->flags & 0x40) {
            Vec3f end[2];
            end[0] = seg[0];
            end[1] = seg[1];
            if (o->insetA != 0.0f) seg[0] = end[0] + (end[1] - end[0]) * o->insetA;
            if (o->insetB != 0.0f) seg[1] = end[0] + (end[1] - end[0]) * o->insetB;
        }
        if (o->flags & 0x800) {
            Vec3f mid = (seg[0] + seg[1]) * 0.5f;
            float half = (seg[0] - seg[1]).Length() * 0.5f;
            seg[0] = mid;
            SubY(seg[0], half);
            seg[1] = mid;
            AddY(seg[1], half);
        }
        break;
    case 1:
        seg[0] = *o->from;
        seg[1] = *o->to;
        break;
    case 2:
        break;
    }
    fn_802A3DD8(o, dt, seg);
}
