#include "port/types.h"
#include "game/vtab.h"
inline void* operator new(unsigned, void* p) { return p; }
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; };
struct Ob { char pad[0x14]; VS1(a) virtual V3 S1(float); virtual int S2(); virtual float S3(V3*); };
struct Sub { char pad[0x4]; GP(Ob) ob; char pad1[0xa0 - 8]; VS8(a) VS4(b) virtual void S12(); };
extern "C" {
extern const F32 lbl_8037CAE0[];
extern const F32 lbl_8037CAE4[];
int fn_80202138(void*);
void fn_801E3D78(void*, int);
void fn_801FCFD4(void*, int);
void fn_80205600(float, void*);
void fn_80205704(float, void*);
}
extern "C" int fn_801E2198(char* o)
{
    if (!fn_80202138(o))
        return 0;
    float k = lbl_8037CAE0[0];
    int z = 0;
    float k2 = lbl_8037CAE4[0];
    F(int, o, 0x4d8) = z;
    F(int, o, 0x4b8) = z;
    F(int, o, 0x4bc) = z;
    F(float, o, 0x4dc) = k;
    F(int, o, 0x3f0) = 2;
    F(float, o, 0x4e8) = k2;
    F(float, o, 0x4e0) = k2;
    F(float, o, 0x4e4) = k2;
    fn_801E3D78(o, 0);
    F(int, o, 0x4b0) = z;
    if (F(int, o, 0x264)) {
        Sub* s = (Sub*)(o + 0x40c);
        fn_801FCFD4(s, 0);
        if (s->ob) {
            F(char*, o, 0x40c) = o;
            F(int, o, 0x4b0) = 1;
            V3 p = F(V3, o, 0x34);
            float f = s->ob->S3(&p);
            s->S12();
            new (&p) V3(s->ob->S1(f));
            F(V3, o, 0x34) = p;
            if (F(int, s, 0x98)) {
                fn_80205600(k, o);
                fn_80205704(k, o);
            }
        }
    }
    return 1;
}
