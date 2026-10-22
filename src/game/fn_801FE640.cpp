#include "port/types.h"
// ppcdiff: vfill=3
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92000000,f1=0.016 PPC_POKE=0x9200008c=0,0x9200002c=0x41a00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x00000000,0x9200003c=0x00000000,0x92000040=0x3f800000,0x92000044=0x40a00000,0x92000048=0x00000000,0x9200004c=0x40a00000
// ppcdiff-run: PPC_VRET=1 PPC_SANE=1 PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200008c=0,0x9200002c=0x41a00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x00000000,0x9200003c=0x00000000,0x92000040=0x3f800000,0x92000044=0x40a00000,0x92000048=0x00000000,0x9200004c=0x40a00000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92000000,f1=0.016 PPC_POKE=0x9200008c=0,0x9200002c=0x41700000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x00000000,0x92000044=0x42c80000,0x92000048=0x40400000,0x9200004c=0x3f800000
// ppcdiff-run: PPC_VRET=1 PPC_SANE=1 PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200008c=0,0x9200002c=0x41700000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x00000000,0x92000044=0x42c80000,0x92000048=0x40400000,0x9200004c=0x3f800000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92000000,f1=0.016 PPC_POKE=0x9200008c=0,0x9200002c=0x41f00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f19999a,0x9200003c=0x00000000,0x92000040=0x3f4ccccd,0x92000044=0x3dcccccd,0x92000048=0x00000000,0x9200004c=0x3dcccccd
// ppcdiff-run: PPC_VRET=1 PPC_SANE=1 PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200008c=0,0x9200002c=0x41f00000,0x92000034=0x3f4ccccd,0x9200001c=0x40000000,0x92000004=0x92100000,0x92000038=0x3f19999a,0x9200003c=0x00000000,0x92000040=0x3f4ccccd,0x92000044=0x3dcccccd,0x92000048=0x00000000,0x9200004c=0x3dcccccd
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200008c=0,0x9200002c=0x40a00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200008c=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Path { char pad[0x14]; VS1(a) virtual Vec3f At1(float); virtual Vec3f At2(float); };
extern "C" {
extern const F32 lbl_8037D0E0[], lbl_8037D0E4[], lbl_8037D0E8[], lbl_8037D0EC[], lbl_8037D0F0[];
float fn_8018BDD4(float);
float fn_8018CF54(float);
}
extern "C" int fn_801FE640(char* o, float dt)
{
    if (F(int, o, 0x8c) || !(F(float, o, 0x2c) >= lbl_8037D0E0[0]))
        return 1;
    float s = F(float, o, 0x2c);
    float lim = s * s / (F(float, o, 0x34) * lbl_8037D0E8[0]);
    Vec3f A = F(Vec3f, o, 0x38);
    Vec3f B = F(Vec3f, o, 0x44);
    float f30 = lim * dt;
    float t = dt * s + F(float, o, 0x1c);
    Path* p = F(Path*, o, 4);
    Vec3f c0 = p->At1(t);
    Vec3f C = c0;
    Vec3f d0 = p->At2(t);
    Vec3f D = d0;
    Vec3f prod(D.x * A.x, D.y * A.y, D.z * A.z);
    float dot = prod.x + prod.y + prod.z;
    float hi = lbl_8037D0EC[0];
    float lo = lbl_8037D0F0[0];
    if (dot > hi)
        dot = hi;
    else if (dot < lo)
        dot = lo;
    if (dot < lo)
        dot = lo;
    if (dot > hi)
        dot = hi;
    float th = fn_8018BDD4(dot);
    Vec3f dv(B.x - C.x, B.y - C.y, B.z - C.z);
    Vec3f sq(dv.x * dv.x, dv.y * dv.y, dv.z * dv.z);
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    return len / th >= f30;
}
