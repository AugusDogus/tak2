#include "port/types.h"
extern "C" void fn_80206C10(void* o, float);
struct V { F32 x, y, z; };
extern "C" void fn_80209A9C(char* o, float pf1) {
    if (*(S32*)(o + 0x250)) {
        fn_80206C10(o, pf1);
        if (*(S32*)(o + 0x270) == 0) {
            F32* m = (F32*)(o + 0x34);
            F32* M = (F32*)(o + 0x40);
            F32* t = (F32*)(o + 0x288);
            V v;
            float x = t[1] * M[3];
            x = t[0] * M[0] + x;
            v.x = t[2] * M[6] + x;
            float y = t[1] * M[4];
            y = t[0] * M[1] + y;
            v.y = t[2] * M[7] + y;
            float z = t[1] * M[5];
            z = t[0] * M[2] + z;
            v.z = t[2] * M[8] + z;
            V w;
            w.x = v.x + m[0]; w.z = v.z + m[2]; w.y = v.y + m[1];
            *(V*)(o + 0x27c) = w;
        }
    }
}
