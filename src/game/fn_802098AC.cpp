#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct M9 { F32 m[9]; };
struct T { U32 w0; char pad[0x34 - 4]; V3 p; V3 m0; char pad2[0x74 - 0x40 - 0x0]; };
extern "C" {
extern U32 lbl_803C5D1C[];
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802098AC(char* o)
{
    if (F(int, o, 0x250)) {
        F(M9, o, 0x314) = F(M9, o, 0x40);
        F(V3, o, 0x338) = F(V3, o, 0x2a0);
        F(V3, o, 0x344) = F(V3, o, 0x2b8);
        F(V3, o, 0x350) = F(V3, o, 0x2c4);
        F(V3, o, 0x35c) = F(V3, o, 0x2f4);
        F(float, o, 0x368) = F(float, F(char*, o, 0x80), 0x8c);
        char* t = F(char*, o, 0x3a4);
        if (t) {
            V3 d(F(float, o, 0x34) - F(float, t, 0x34), F(float, o, 0x38) - F(float, t, 0x38), F(float, o, 0x3c) - F(float, t, 0x3c));
            F32* m = (F32*)(t + 0x40);
            V3 r(d.x * m[0] + d.y * m[1] + d.z * m[2], d.x * m[3] + d.y * m[4] + d.z * m[5], d.x * m[6] + d.y * m[7] + d.z * m[8]);
            F(V3, o, 0x3a8) = r;
            char* t2 = F(char*, o, 0x3a4);
            float f;
            if ((F(unsigned, t2, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0])
                f = F(float, t2, 0x2a4);
            else
                f = F(float, t2, 0x74);
            F(float, o, 0x3b4) = f;
        }
    }
}
