#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x9200000c=0,0x92000000=0x92100000,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000010=0 PPC_RET=fn_8026556C=1,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x9200000c=0,0x92000000=0x92100000,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000010=0 PPC_RET=fn_8026556C=0,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1000 PPC_POKE=0x9200000c=1,0x92000000=0x92100000,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000010=0x40000000,0x92000014=0x3dcccccd,0x92000020=0x3e4ccccd PPC_RET=fn_8026556C=0,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1000 PPC_POKE=0x9200000c=1,0x92000000=0,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000010=0x40000000,0x92000014=0x3dcccccd,0x92000020=0x42480000 PPC_RET=fn_8026556C=0,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1000 PPC_POKE=0x9200000c=3,0x92000000=0x92100000,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000024=0x40000000,0x92000028=0x3dcccccd,0x92000034=0x3e4ccccd PPC_RET=fn_8026556C=0,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1000 PPC_POKE=0x9200000c=3,0x92000000=0,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000024=0x40000000,0x92000028=0x3dcccccd,0x92000034=0x42480000 PPC_RET=fn_8026556C=0,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x9200000c=2,0x92000000=0,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=5,0x92000010=0 PPC_RET=fn_8026556C=0,fn_80265664=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x9200000c=2,0x92000000=0,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=50,0x92000010=0 PPC_RET=fn_8026556C=0,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x9200000c=2,0x92000000=0,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000010=0 PPC_RET=fn_8026556C=1,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=10 PPC_POKE=0x9200000c=5,0x92000000=0,0x92000004=0x92200000,0x92000008=0x92300000,0x920000a8=0,0x92000010=0 PPC_RET=fn_8026556C=0,fn_80265664=0
// ppcdiff-run: PPC_ARGS=a1=0
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Sub { F32 k; F32 t0; VS2(a) virtual float Eval(float t); };
struct SubD : Sub { S32 pad; F32 len; };
extern "C" {
extern const F32 lbl_80381D38[];
extern const F32 lbl_80381D3C[];
extern const F32 lbl_80381D40[];
int fn_8026556C(void*);
void fn_802653E4(void*, unsigned);
void fn_802648D4(void*, void*, float);
void fn_802650D8(void*, float);
unsigned fn_80265480(void*, unsigned);
int fn_80265664(void*);
void fn_80265080(void*);
void fn_80265360(void*, unsigned);
}
extern "C" void fn_80264E3C(char* o, unsigned t)
{
    int st = F(int, o, 0xc);
    if (st == 0) {
        if (fn_8026556C(o + 0x70) != 1)
            fn_802653E4(o, t);
    } else if (st == 1) {
        SubD* s = (SubD*)(o + 0x10);
        float ft = (float)t * lbl_80381D38[0];
        float v = s->k * s->Eval(ft - s->t0);
        if (F(void*, o, 0)) {
            fn_802648D4(F(void*, o, 0), F(void*, o, 4), v);
            fn_802648D4(F(void*, o, 0), F(void*, o, 8), v);
        }
        if (!(ft - s->t0 - s->len <= lbl_80381D3C[0]))
            F(int, o, 0xc) = 2;
    } else if (st == 3) {
        SubD* s = (SubD*)(o + 0x24);
        float ft = (float)t * lbl_80381D38[0];
        float v = s->k * s->Eval(ft - s->t0);
        if (F(void*, o, 0)) {
            fn_802648D4(F(void*, o, 0), F(void*, o, 4), v);
            fn_802648D4(F(void*, o, 0), F(void*, o, 8), v);
        }
        if (!(ft - s->t0 - s->len <= lbl_80381D3C[0]))
            fn_80265080(o);
    } else if (st == 2) {
        unsigned a8 = F(unsigned, o, 0xa8);
        if (a8 && t > a8) {
            fn_802650D8(o, lbl_80381D40[0]);
            F(unsigned, o, 0xa8) = fn_80265480(o, t);
        }
        if (fn_8026556C(o + 0x70) != 1) {
            if (fn_80265664(o + 0x38))
                fn_80265080(o);
            else
                fn_80265360(o, t);
        }
    }
}
