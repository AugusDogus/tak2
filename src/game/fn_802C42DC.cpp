#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern const F32 lbl_80384AD8[]; extern const F32 lbl_80384ADC[]; extern char lbl_8037FEF0[]; extern char lbl_80344EA0[]; void fn_8021912C(void* o); }
struct V { F32 x, y, z; };
struct Obj { S32 a28; char pad[0x10 - 4]; GP(char) vt; S32 c; GP(void) p40; GP(void) p44; S32 s48; };
struct Loc { S32 i8; V v0c; V v18; S32 padx; Obj o; };
extern "C" void fn_802C42DC(char* o, F32* p) {
    Loc l;
    float x = p[0];
    l.i8 = 3;
    l.v0c.x = x;
    float k1 = lbl_80384AD8[0];
    l.v0c.z = p[1];
    l.v0c.y = k1;
    float z = p[2];
    float k2 = lbl_80384ADC[0];
    float w = p[3];
    l.v18.x = z;
    l.v18.z = w;
    l.v18.y = k2;
    char* vt2 = lbl_80344EA0;
    l.o.c = 6;
    l.o.vt = lbl_8037FEF0;
    l.o.p40 = &l.i8;
    l.o.p44 = o + 8;
    l.o.a28 = 0;
    l.o.s48 = 0;
    fn_8021912C(&l.o);
    l.o.vt = vt2;
}
