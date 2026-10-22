#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80382D5C[], lbl_80382D60[];
int fn_8026BB24(void*);
float fn_8018CF54(float);
}
extern "C" void fn_8026E158(char* o)
{
    int i;
    if (fn_8026BB24(o)) {
        for (i = 0; i < F(int, o, 0x20) - 1; i++) {
            F(char*, F(char*, o, 0x24), i * 0x1c) = F(char*, o, 0x1c) + i * 0xc;
            F(char*, F(char*, o, 0x24) + i * 0x1c, 4) = F(char*, o, 0x1c) + (i + 1) * 0xc;
        }
        F(char*, F(char*, o, 0x24) + F(int, o, 0x20) * 0x1c, -0x1c) = F(char*, o, 0x1c) + (F(int, o, 0x18) * 0xc - 0xc);
        F(char*, F(char*, o, 0x24) + F(int, o, 0x20) * 0x1c, -0x18) = F(char*, o, 0x1c);
    } else {
        for (i = 0; i < F(int, o, 0x20); i++) {
            F(char*, F(char*, o, 0x24), i * 0x1c) = F(char*, o, 0x1c) + i * 0xc;
            F(char*, F(char*, o, 0x24) + i * 0x1c, 4) = F(char*, o, 0x1c) + (i + 1) * 0xc;
        }
    }
    F(float, o, 8) = lbl_80382D5C[0];
    for (i = 0; i < F(int, o, 0x20); i++) {
        char* s = F(char*, o, 0x24) + i * 0x1c;
        Vec3f* a = F(Vec3f*, s, 0);
        Vec3f* b = F(Vec3f*, s, 4);
        Vec3f d(b->x - a->x, b->y - a->y, b->z - a->z);
        Vec3f sq(d.x * d.x, d.y * d.y, d.z * d.z);
        F(float, F(char*, o, 0x24) + i * 0x1c, 0x14) = fn_8018CF54(sq.x + sq.y + sq.z);
        char* s2 = F(char*, o, 0x24) + i * 0x1c;
        F(float, o, 8) = F(float, o, 8) + F(float, s2, 0x14);
        float len = F(float, s2, 0x14);
        if (len != lbl_80382D5C[0]) {
            float inv = lbl_80382D60[0] / len;
            Vec3f n(d.x * inv, d.y * inv, d.z * inv);
            d = n;
        }
        F(Vec3f, F(char*, o, 0x24) + i * 0x1c, 8) = d;
    }
    float acc = lbl_80382D5C[0];
    for (i = 0; i < F(int, o, 0x20); i++) {
        F(float, F(char*, o, 0x24) + i * 0x1c, 0x18) = acc;
        acc = acc + F(float, F(char*, o, 0x24) + i * 0x1c, 0x14);
    }
}
