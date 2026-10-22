// ppcdiff-plain: off random item counts (+0x18, +0x34) loop past the step limit; steered objects below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=2
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x803D617C=0,0x803D6180=0x01000000,0x803D6184=0,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=2,0x81000038=0x84000000,0x81000040=0x84000100,0x81000041=0,0x81000004=2
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,f2=0.0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,f2=100.0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=0,0x804057FC=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,f2=-1.0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=3,0x804057FC=0x40a00000
// ppcdiff-run: PPC_POKE=0x803D617C=0,0x803D6180=0
#include "port/types.h"
// ppcdiff-plain: off random item counts (+0x18, +0x34) loop past the step limit; steered objects below
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char lbl_803D617C[];
extern Vec3f lbl_803A8D18;
extern const F32 lbl_80383344[], lbl_80383348[];
extern F32 lbl_804057FC[1];
void fn_802BA708(Vec3f*);
void fn_802BA8E8(int, void*, float);
void fn_8027933C(void*, int);
}
extern "C" void fn_80277F80(char* o, int flag, float f31, float f30)
{
    int k = 0;
    if (F(S32, lbl_803D617C, 0) == 0 && F(S32, lbl_803D617C, 4) == 0)
        return;
    unsigned n = F(U32, o, 4);
    if (n == 0) {
        Vec3f p = lbl_803A8D18;
        fn_802BA708(&p);
    } else if (n > 1) {
        float a = F(F32, o, 0xc);
        float b = F(F32, o, 0x14);
        Vec3f* P0 = F(GP(Vec3f), o, 8);
        float s = a + b;
        float wb = b / s;
        Vec3f* P1 = F(GP(Vec3f), o, 0x10);
        float wa = a / s;
        Vec4f v0(P0->x * wb, P0->y * wb, P0->z * wb, lbl_80383344[0]);
        Vec4f v1(P1->x * wa, P1->y * wa, P1->z * wa, lbl_80383344[0]);
        Vec4f sum(v0.x + v1.x, v0.y + v1.y, v0.z + v1.z, lbl_80383344[0]);
        Vec3f p(sum.x, sum.y, sum.z);
        fn_802BA708(&p);
    } else {
        Vec3f p = *F(GP(Vec3f), o, 8);
        fn_802BA708(&p);
    }
    char* it = o;
    for (unsigned i = 0; i < F(U32, o, 0x18); i++, it += 8) {
        if (flag == 0) {
            fn_802BA8E8(k, F(GP(void), it, 0x1c), f31);
            k++;
        } else if (!(f30 >= lbl_80383348[0])) {
            char* obj = F(GP(char), it, 0x1c);
            float r = F(F32, obj, 0x58) * F(F32, obj, 0x58) * F(F32, it, 0x20);
            if (!(r >= lbl_804057FC[0])) {
                fn_802BA8E8(k, obj, f31);
                k++;
            }
        }
    }
    char* jt = o + 0x38;
    for (unsigned j = 0; j < F(U32, o, 0x34); j++) {
        fn_802BA8E8(k, F(GP(void), jt, 0), f31);
        jt += 8;
        k++;
    }
    fn_8027933C(lbl_803D617C, k);
}
