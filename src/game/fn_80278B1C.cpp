// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=1,0x81000000=4,0x81000014=0x82000000,0x82000000=0x83000000,0x82000004=0x83000100,0x82000008=0x83000200,0x8200000c=0x83000300,0x8300004c=0,0x8300014c=4,0x8300024c=5,0x8300034c=4,0x83000100=0x40000000,0x83000104=0x3f800000,0x83000108=0,0x83000300=0x3f800000,0x83000304=0,0x83000308=0,0x81000004=2,0x81000018=0x84000000,0x84000000=0x85000000,0x84000004=0x85000100,0x8500004c=0,0x8500014c=3
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=1,0x81000000=4,0x81000014=0x82000000,0x82000000=0x83000000,0x82000004=0x83000100,0x82000008=0x83000200,0x8200000c=0x83000300,0x8300004c=0,0x8300014c=4,0x8300024c=5,0x8300034c=4,0x83000100=0x40400000,0x83000104=0,0x83000108=0,0x83000300=0,0x83000304=0x40266666,0x83000308=0,0x81000004=2,0x81000018=0x84000000,0x84000000=0x85000000,0x84000004=0x85000100,0x8500004c=0,0x8500014c=3
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=1,0x81000000=4,0x81000014=0x82000000,0x82000000=0x83000000,0x82000004=0x83000100,0x82000008=0x83000200,0x8200000c=0x83000300,0x8300004c=0,0x8300014c=4,0x8300024c=5,0x8300034c=4,0x83000100=0x40000000,0x83000104=0x3f800000,0x83000108=0,0x83000300=0x3f800000,0x83000304=0,0x83000308=0,0x81000004=2,0x81000018=0x84000000,0x84000000=0x85000000,0x84000004=0x85000100,0x8500004c=0,0x8500014c=3,0x8300014c=1,0x8300034c=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const double lbl_80383398[];
extern const F32 lbl_80383394[];
extern const F32 lbl_803833A0[];
extern F32 lbl_80405804[1];
extern U32 lbl_803D5268[];
void fn_8028B0A0(void);
void fn_80278D94(void*, void*);
void fn_8028AB9C(void*);
void fn_8028B404(Vec3f*, Vec3f*);
}
extern "C" void fn_80278B1C(char* o)
{
    int ok = 0;
    if (F(S32, o, 0x30))
        if (F(S32, o, 0x38))
            ok = 1;
    if (!ok)
        return;
    fn_8028B0A0();
    lbl_80405804[0] = (float)lbl_803D5268[0] * lbl_803833A0[0] + lbl_80405804[0];
    char* best = 0;
    float mx = lbl_80383394[0];
    for (unsigned i = 0; i < F(U32, o, 0); i++) {
        char* it = F(GP(GP(char)), o, 0x14)[i];
        if (F(S32, it, 0x4c) == 0)
            fn_80278D94(o, it);
        if (F(S32, it, 0x4c) == 4) {
            float x = F(F32, it, 0), y = F(F32, it, 4), z = F(F32, it, 8), w = F(F32, it, 0xc);
            Vec4f sq(x * x, y * y, z * z, w * w);
            Vec3f s3(sq.x, sq.y, sq.z);
            float s = s3.x + s3.y + s3.z;
            if (!(s <= mx)) {
                mx = s;
                best = it;
            }
        }
        if (F(S32, it, 0x4c) == 5)
            fn_8028AB9C(it);
    }
    int have = best != 0;
    for (unsigned i = 0; i < F(U32, o, 4); i++) {
        char* it = F(GP(GP(char)), o, 0x18)[i];
        if (F(S32, it, 0x4c) == 0)
            fn_80278D94(o, it);
    }
    if (have) {
        Vec3f a = F(Vec3f, best, 0);
        Vec3f b = F(Vec3f, best, 0x10);
        Vec3f a2 = a;
        fn_8028B404(&b, &a2);
    }
    for (unsigned i = 0; i < F(U32, o, 4); i++) {
        char* it = F(GP(GP(char)), o, 0x18)[i];
        if (F(S32, it, 0x4c) == 0)
            fn_80278D94(o, it);
    }
}
