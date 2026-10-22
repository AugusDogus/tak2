#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x4e6e6b28,0x92000004=0x3f800000,0x92000008=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0xce6e6b28,0x92000008=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x4e6e6b28
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DF2C=0
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DF2C=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DF2C=2
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DF2C=0
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DF2C=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DF2C=2
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_8026BB24=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80382CBC[];
extern const F32 lbl_80382CC0[];
extern const F32 lbl_80382CC4[];
extern const F32 lbl_80382CC8[];
extern const char lbl_80382C74[];
extern GP(void) lbl_804057B0;
void fn_801B77D8(const char*, ...);
void fn_801BCD70(void*);
void fn_801BCE44(void*);
int fn_8026DF2C(void*, Vec3f*);
int fn_8026BB24(void*);
float fn_8026BBA8(void*, Vec3f*, int, int, F32*);
}
// out a2=3
extern "C" float fn_8026D014(char* o, Vec3f* in)
{
    float lo = lbl_80382CBC[0];
    float hi = lbl_80382CC0[0];
    if (in->x < lo || in->x > hi || in->y < lo || in->y > hi || in->z < lo || !(in->y <= hi)) {
        Vec3f* c = F(Vec3f*, o, 0x1c);
        fn_801B77D8(lbl_80382C74, in->x, in->y, in->z, c->x, c->y, c->z);
        *in = *c;
    }
    fn_801BCD70(lbl_804057B0);
    Vec3f* p = (Vec3f*)(o + 0x30);
    if (p->x != in->x || p->y != in->y || p->z != in->z) {
        Vec3f cp = *in;
        int idx = fn_8026DF2C(o, &cp);
        int orig = idx;
        int lo_i;
        if (fn_8026BB24(o)) {
            if (idx == 0)
                lo_i = F(int, o, 0x20) - 1;
            else
                lo_i = idx - 1;
        } else {
            if (idx == 0)
                lo_i = 0;
            else if (idx == F(int, o, 0x20)) {
                lo_i = orig - 1;
                idx = idx - 1;
            } else
                lo_i = idx - 1;
        }
        char* tb = F(char*, o, 0x24);
        float o1;
        float o2;
        int a1 = F(int, tb, lo_i * 0x1c);
        int b1 = F(int, tb + lo_i * 0x1c, 4);
        int a2 = F(int, tb, idx * 0x1c);
        int b2 = F(int, tb + idx * 0x1c, 4);
        float d1 = fn_8026BBA8(o, in, a1, b1, &o1);
        float d2 = fn_8026BBA8(o, in, a2, b2, &o2);
        float best, ov;
        int sel;
        if (!(d1 >= d2)) {
            best = d1;
            ov = o1;
            sel = lo_i;
        } else {
            ov = o2;
            sel = idx;
            best = d2;
        }
        if (lbl_80382CC4[0] < ov)
            ov = lbl_80382CC4[0];
        if (lbl_80382CC8[0] > ov)
            ov = lbl_80382CC8[0];
        *p = *in;
        F(float, o, 0x3c) = best;
        char* rec = F(char*, o, 0x24) + sel * 0x1c;
        F(float, o, 0x44) = ov;
        F(float, o, 0x40) = ov * F(float, rec, 0x14) + F(float, rec, 0x18);
        F(int, o, 0x48) = lo_i;
        F(int, o, 0x4c) = idx;
    }
    fn_801BCE44(lbl_804057B0);
    return F(float, o, 0x40);
}
