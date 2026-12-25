#include "port/types.h"
extern "C" const float lbl_80382F70[];
struct V3 { F32 x, y, z; };
extern "C" V3 lbl_803D5768;
// Static initialisation: a constant vector, priority 0xffff.
extern "C" void BezierPath__ConstructOrDestroyStatics(int init, int prio)
{
    if (prio == 0xffff && init) {
        float k = lbl_80382F70[0];
        lbl_803D5768.x = k;
        lbl_803D5768.y = k;
        lbl_803D5768.z = k;
    }
}
