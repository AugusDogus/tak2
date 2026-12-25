#include "port/types.h"
extern "C" int fn_801CD6C0(void* o, int id, int e);
// The smallest result of fn_801CD6C0 over the used slots (5 when there are none).
extern "C" int CameraLOD__ComputeLevel(char* o, int id)
{
    int best = 5;
    int i = 0;
    if (i < PORT_F(S32, o, 0x3c)) {
    S32* t = (S32*)(o + 0x40);
    do {
        int e = *t++;
        if (e != 0) {
            int r = fn_801CD6C0(o, id, e);
            if (r < best) best = r;
        }
        i++;
    } while (i < PORT_F(S32, o, 0x3c));
    }
    return best;
}
