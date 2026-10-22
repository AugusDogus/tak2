#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80274F60=0x92100000 PPC_POKE=0x92000030=0,0x92100000=0x00040000,0x92100004=0x92200000,0x92100008=0x92210000,0x9210000c=0x92220000,0x92100010=0x92230000,0x9220004c=0,0x92200000=0x3f800000,0x92200004=0x40000000,0x92200008=0x40400000,0x92200060=0x3f000000,0x92200028=0x40400000,0x9220002c=0x40800000,0x92200030=0x41400000,0x92200070=2,0x9221004c=4,0x92210000=0x40000000,0x92210004=0x40400000,0x92210008=0x40800000,0x92210060=0x3f000000,0x92210028=0x40400000,0x9221002c=0x40800000,0x92210030=0x41400000,0x92210070=2,0x9222004c=5,0x92220000=0x40400000,0x92220004=0x40800000,0x92220008=0x40a00000,0x92220060=0x3f000000,0x92220028=0x40400000,0x9222002c=0x40800000,0x92220030=0x41400000,0x92220070=2,0x9223004c=7,0x92230000=0x40800000,0x92230004=0x40a00000,0x92230008=0x40c00000,0x92230060=0x3f000000,0x92230028=0x40400000,0x9223002c=0x40800000,0x92230030=0x41400000,0x92230070=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80274F60=0 PPC_POKE=0x92000030=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000030=1
// ppcdiff-run: PPC_RET=fn_80274F60=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383360[];
extern char lbl_803831D4[];
extern S32 lbl_803D53F4;
char* fn_80274F60(int, char*, int, int);
float fn_8018CF54(float);
}
extern "C" void fn_80278358(char* o)
{
    F(int, o, 0) = 0;
    if (F(int, o, 0x30) != 0)
        return;
    char* blk = fn_80274F60(0x200, lbl_803831D4, lbl_803D53F4, 0);
    if (!blk)
        return;
    F(char*, o, 0x14) = blk + 4;
    F(int, o, 0x38) = 1;
    F(int, o, 0) = F(unsigned short, blk, 0);
    F(int, o, 0x30) = 1;
    float w = lbl_80383360[0];
    for (unsigned i = 0; i < F(unsigned, o, 0); i++) {
        char* e = F(GP(char)*, o, 0x14)[i];
        unsigned kind = F(unsigned, e, 0x4c);
        if (kind == 0) {
            F(unsigned, e, 0x70) = F(unsigned, e, 0x70) | 1;
            float s = F(float, e, 0x60);
            Vec4f v(F(float, e, 0) * s, F(float, e, 4) * s, F(float, e, 8) * s, w);
            Vec4f v2 = v;
            F(Vec4f, e, 0) = v2;
            Vec4f cp = F(Vec4f, e, 0);
            F(int, o, 0x10) = F(int, o, 0x10) + 1;
        } else if (kind == 4) {
            F(unsigned, e, 0x70) = F(unsigned, e, 0x70) | 1;
            Vec3f& n = F(Vec3f, e, 0x28);
            Vec3f sq(n.x * n.x, n.y * n.y, n.z * n.z);
            float inv = w / fn_8018CF54(sq.x + sq.y + sq.z);
            Vec3f m(n.x * inv, n.y * inv, n.z * inv);
            n = m;
            Vec3f cp = n;
            float s = F(float, e, 0x60);
            Vec4f v(F(float, e, 0) * s, F(float, e, 4) * s, F(float, e, 8) * s, w);
            Vec4f v2 = v;
            F(Vec4f, e, 0) = v2;
            Vec4f cp2 = F(Vec4f, e, 0);
            F(int, o, 0xc) = F(int, o, 0xc) + 1;
        } else if (kind == 5) {
            F(unsigned, e, 0x70) = F(unsigned, e, 0x70) | 1;
            F(int, o, 8) = F(int, o, 8) + 1;
        }
    }
}
