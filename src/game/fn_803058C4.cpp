// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000040=0x92100000,0x92100144=0x92200000,0x92200004=2,0x92200000=0x92300000,0x92300000=0x92400000,0x92300004=0x92410000,0x92400008=0x03000000,0x92410008=0x01000000 PPC_VRET=0x92500000 PPC_RET=fn_8030562C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000040=0x92100000,0x92100144=0x92200000,0x92200004=2,0x92200000=0x92300000,0x92300000=0x92400000,0x92300004=0x92410000,0x92400008=0x00000000,0x92410008=0x02000000 PPC_VRET=0x92500000 PPC_RET=fn_8030562C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000040=0x92100000,0x92100144=0x92200000,0x92200004=2,0x92200000=0x92300000,0x92300000=0x92400000,0x92300004=0x92410000,0x92400008=0x03000000,0x92410008=0x02000000 PPC_VRET=0x92500000 PPC_RET=fn_8030562C=0x101
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000040=0x92100000,0x92100144=0x92200000,0x92200004=2,0x92200000=0x92300000,0x92300000=0x92400000,0x92300004=0x92410000,0x92400008=0x03000000,0x92410008=0x02000000 PPC_VRET=0x92500000 PPC_RET=fn_8030562C=0x100
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000040=0x92100000,0x92100144=0x92200000,0x92200004=0
// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off the emitter array count is random; the runs build two emitters
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
int fn_8030562C(char* t, int node, int depth, float cx, float cz, float half, float x0, float z0, float x1, float z1);
}
struct Emitter { char pad[0x18]; virtual Vec3f* Pos(); };
// For every ripple/footprint source of the terrain patch (t; sources in the array at +0x40 -> +0x144, walked from
// the last), each of its rings (count byte +8, radius shrinking from +4 towards +0 over the rings) is stamped into
// the patch's quadtree: the source position goes through the patch matrix (+0x4c) and the ring's box (radius scaled
// by +0x128 / +0x130) is passed to fn_8030562C with the ring index as depth. Stops when a stamp returns over 0x100.
extern "C" void fn_803058C4(char* t)
{
    char* arr = F(GP(char), F(GP(char), t, 0x40), 0x144);
    S32 n = F(S32, arr, 4);
    if (n == 0) return;
    for (S32 i = n - 1; i >= 0; i--) {
        arr = F(GP(char), F(GP(char), t, 0x40), 0x144);
        S32 cnt = F(S32, arr, 4);
        S32 idx = i;
        while (idx < 0) idx += cnt;
        while (idx >= cnt) idx -= cnt;
        char* e = F(GP(char), F(GP(char), arr, 0), idx * 4);
        U32 rings = F(U8, e, 8);
        if (rings == 0) continue;
        float r = F(F32, e, 4);
        float dr = 0.0f;
        if (rings > 1) dr = (r - F(F32, e, 0)) / (float)(S32)(rings - 1);
        Vec3f* p = ((Emitter*)e)->Pos();
        float x = p->x, y = p->y, z = p->z;
        F32* m = (F32*)(t + 0x4c);
        float wx = z * m[8] + (x * m[0] + y * m[4]) + m[12];
        float wz = z * m[10] + (x * m[2] + y * m[6]) + m[14];
        for (S32 k = 0; k < (S32)F(U8, e, 8); k++) {
            float hx = r * F(F32, t, 0x128);
            float hz = r * F(F32, t, 0x130);
            if (fn_8030562C(t, 0, k, 0.5f, 0.5f, 0.5f, wx - hx, wz - hz, wx + hx, wz + hz) > 0x100) return;
            r -= dr;
        }
    }
}
