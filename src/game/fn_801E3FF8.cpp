#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Sub { char pad[0xa0]; VS8(a) VS3(b) virtual void Set(int); };
struct Blk68 { S32 w[17]; };
extern "C" {
int fn_801E3F88(void*);
int fn_8020B73C(void*, void*, int);
void* memset(void*, int, unsigned);
int fn_801FF770(void*, void*, int);
void* fn_8026C034(void);
int fn_8026C43C(void*, int);
int fn_8026C52C(void*, void*, int);
}
extern "C" int fn_801E3FF8(char* o, char* buf, int save)
{
    int pos;
    if (save) {
        F(int, buf, 0) = 0x12345678;
        F(float, buf, 4) = F(float, o, 0x4dc);
        unsigned v = F(unsigned, buf, 0xc);
        v = (v & ~0x80000000u) | ((F(unsigned, o, 0x4b4) & 1) << 31);
        F(unsigned, buf, 0xc) = v;
        v = (v & ~0x40000000u) | ((F(unsigned, o, 0x4b0) & 1) << 30);
        F(unsigned, buf, 0xc) = v;
        v = (v & ~0x08000000u) | ((F(unsigned, o, 0x4b8) & 1) << 27);
        F(unsigned, buf, 0xc) = v;
        int a = 1;
        if (F(int, o + 0x40c, 4) == 0)
            a = 0;
        v = (v & ~0x20000000u) | (a << 29);
        F(unsigned, buf, 0xc) = v;
        int b = 1;
        if (F(int, o, 0x4d8) == 0)
            b = 0;
        unsigned w = (v & ~0x10000000u) | (b << 28);
        F(unsigned, buf, 0xc) = w;
        pos = fn_801E3F88(o);
        F(int, buf, 8) = pos;
        pos += fn_8020B73C(o, buf + pos, save);
        if (F(unsigned, buf, 0xc) & 0x10000000) {
            char* d = buf + pos;
            memset(d, 0, 0x50);
            *(Blk68*)d = F(Blk68, F(char*, o, 0x4d8), 0);
            pos += 0x50;
        }
        if (F(unsigned, buf, 0xc) & 0x20000000)
            pos += fn_801FF770(o + 0x40c, buf + pos, save);
        return pos;
    }
    F(float, o, 0x4dc) = F(float, buf, 4);
    F(unsigned, o, 0x4b4) = F(unsigned, buf, 0xc) >> 31;
    F(unsigned, o, 0x4b0) = (F(unsigned, buf, 0xc) >> 30) & 1;
    F(unsigned, o, 0x4b8) = (F(unsigned, buf, 0xc) >> 27) & 1;
    pos = fn_801E3F88(o);
    pos += fn_8020B73C(o, buf + pos, 0);
    if (F(unsigned, buf, 0xc) & 0x10000000) {
        if (F(int, o, 0x4d8) == 0)
            F(void*, o, 0x4d8) = operator new(0x44);
        F(Blk68, F(char*, o, 0x4d8), 0) = F(Blk68, buf + pos, 0);
        pos += 0x50;
    }
    if (F(unsigned, buf, 0xc) & 0x20000000) {
        char* s = o + 0x40c;
        int q = fn_8026C43C(fn_8026C034(), F(int, s, 4));
        if (q) {
            Vec3f v = F(Vec3f, o, 0x34);
            int idx = fn_8026C52C(fn_8026C034(), &v, q);
            if (idx != 0 && idx != F(int, s, 4))
                ((Sub*)s)->Set(idx);
        }
        pos += fn_801FF770(s, buf + pos, save);
    } else
        pos += 0;
    return pos;
}
