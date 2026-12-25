#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char CProtagonist__vtable[]; extern const F32 lbl_80380A54[]; int fn_8023A7FC(void* o, int); int fn_8022944C(void* a, void* b, void* c, int d); }
extern "C" char* fn_802500A0(char* o, int pa4) {
    int zero = 0;
    char* sub = o + 0x138;
    fn_8023A7FC(o, pa4);
    F(int, o, 0x134) = zero;
    F(char*, o, 0x30) = CProtagonist__vtable;
    fn_8022944C(sub, o + 0x40, o + 0x34, 0);
    F(int, o, 0x18c) = zero;
    float k = lbl_80380A54[0];
    F(int, o, 0x184) = zero;
    F32* p = (F32*)(o + 0x174);
    F(float, o, 0x174) = k;
    p[1] = k;
    p[2] = k;
    p[3] = k;
    F(char*, o, 0x2c) = sub;
    F(int, o, 0x160) = zero;
    F(int, o, 0x164) = zero;
    F(int, o, 0x168) = zero;
    F(int, o, 0x16c) = zero;
    F(int, o, 0x128) = zero;
    F(int, o, 0x188) = zero;
    return o;
}
