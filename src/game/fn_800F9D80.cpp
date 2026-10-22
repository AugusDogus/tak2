// ppcdiff-run: --sane PPC_FEWVALS=3 PPC_RET=fn_800FA0CC=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RETSEQ=fn_800FA0CC=0/1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RETSEQ=fn_800FA0CC=0/0/1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RET=fn_800FA0CC=1 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_RET=fn_800FA0CC=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_RET=fn_800FA0CC=0 PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0x92300000,0x92300018=0,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: --sane PPC_POKE=a2+0x1c=0x92100000,0x9210001c=0x92200000,0x92100028=0,0x92200034=0,0x92300018=2,0x92300020=0x92400000,0x92400000=0x92500000,0x9240004c=0x92510000
// ppcdiff-run: PPC_POKE=a2+0x1c=0
// ppcdiff-plain: off random list lengths hit the step limit; the explicit runs cover every path
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern GP(char) lbl_803A81F4[];          // vertex pools by index
int fn_800FA0CC(char* s, Vec3f* n, char* a, char* b, Vec3f* p);   // in a2=3 a3=3 a4=3 a5=3 out a5=3
void fn_800FA334(char* s, Vec3f* p, int c);     // in a2=3
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Sphere query against collision groups: for every group in the list a+0x1c (next +0x28) and every triangle of its
// mesh (0x4c-byte entries at mesh+0x20, each pointing at a triangle) whose owner byte +6 is not the query's own id
// (+0xb8): if the centre (+0x220) is in front of the plane (normal +8, vertices from the pool chosen by byte +0x1f,
// indices +0x14, +0x18 and the 24-bit +0x1c), the closest point is looked for on the three edges (fn_800FA0CC), else
// it is the projection of the centre on the plane; the point is reported to fn_800FA334.
extern "C" void fn_800F9D80(char* s, char* a, int c)
{
    for (char* node = F(GP(char), a, 0x1c); node != 0; node = F(GP(char), node, 0x28)) {
        char* g = F(GP(char), node, 0x1c) + 0x28;
        char* m = F(GP(char), g, 0xc);
        S32 n = 0;
        if (m != 0) n = F(S32, m, 0x18);
        for (S32 i = 0; i < n; i++) {
            char* t = F(GP(char), F(GP(char), F(GP(char), g, 0xc), 0x20), i * 0x4c);
            if (F(U8, t, 6) == F(S32, s, 0xb8)) continue;
            PORT_TEMP0(Vec3f, nrm);
            PORT_TEMP0(Vec3f, p);
            nrm.x = F(F32, t, 8); nrm.y = F(F32, t, 0xc); nrm.z = F(F32, t, 0x10);
            char* pool = lbl_803A81F4[F(U8, t, 0x1f)];
            char* v0 = pool + F(S32, t, 0x14) * 0xc;
            char* v1 = pool + F(S32, t, 0x18) * 0xc;
            char* v2 = pool + (F(U8, t, 0x1c) | (F(U8, t, 0x1d) << 8) | (F(U8, t, 0x1e) << 16)) * 0xc;
            p.x = F(F32, s, 0x220) - F(F32, v0, 0);
            p.y = F(F32, s, 0x224) - F(F32, v0, 4);
            p.z = F(F32, s, 0x228) - F(F32, v0, 8);
            float dist = Mulf(nrm.x, p.x) + Mulf(nrm.y, p.y) + Mulf(nrm.z, p.z);
            if (OLe(dist, 0.0f)) continue;
            if (fn_800FA0CC(s, &nrm, v0, v1, &p) == 0 && fn_800FA0CC(s, &nrm, v1, v2, &p) == 0 &&
                fn_800FA0CC(s, &nrm, v2, v0, &p) == 0) {
                float px = F(F32, s, 0x220) - Mulf(nrm.x, dist);
                float py = F(F32, s, 0x224) - Mulf(nrm.y, dist);
                float pz = F(F32, s, 0x228) - Mulf(nrm.z, dist);
                p.x = px; p.y = py; p.z = pz;
            }
            fn_800FA334(s, &p, c);
        }
    }
}
