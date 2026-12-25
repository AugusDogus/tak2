#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; };
struct Ob { char pad[0x14]; VS1(a) virtual V3 S1(float); virtual int S2(); virtual float S3(V3*); };
struct Sub { char pad[0x4]; GP(Ob) ob; char pad1[0xa0 - 8]; VS8(a) VS4(b) virtual void S12(); };
extern "C" {
int fn_80202138(void*);
void fn_801E3D78(void*, int);
void fn_801FCFD4(void*, int);
void fn_80205600(void*, float);
void fn_80205704(void*, float);
}
extern "C" int fn_801E2198(char* o)
{
    if (!fn_80202138(o))
        return 0;
    F(int, o, 0x4d8) = 0;
    F(int, o, 0x4b8) = 0;
    F(int, o, 0x4bc) = 0;
    F(float, o, 0x4dc) = 0.0f;
    F(int, o, 0x3f0) = 2;
    F(float, o, 0x4e0) = 3.39e38f;
    F(float, o, 0x4e4) = 3.39e38f;
    F(float, o, 0x4e8) = 3.39e38f;
    fn_801E3D78(o, 0);
    F(int, o, 0x4b0) = 0;
    if (F(int, o, 0x264)) {
        Sub* s = (Sub*)(o + 0x40c);
        fn_801FCFD4(s, 0);
        if (s->ob) {
            F(char*, o, 0x40c) = o;
            F(int, o, 0x4b0) = 1;
            float f;
            {
                V3 p = F(V3, o, 0x34);
                f = s->ob->S3(&p);
            }
            ((Sub*)(o + 0x40c))->S12();
            F(V3, o, 0x34) = s->ob->S1(f);
            if (F(int, s, 0x98)) {
                fn_80205600(o, 0.0f);
                fn_80205704(o, 0.0f);
            }
        }
    }
    return 1;
}
