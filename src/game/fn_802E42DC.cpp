#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8038A0A4[], lbl_8038A0A8[];
}
extern "C" int fn_802E42DC(char* o, int a, int b)
{
    float z0 = lbl_8038A0A4[0];
    Vec3f t(z0, z0, lbl_8038A0A8[0]);
    for (int j = 0; j < F(int, o, 0x98); j++) {
        Vec4f p1((float)a * F(float, o, 0x9c), (float)j * F(float, o, 0xa0), z0, z0);
        Vec4f c1 = p1;
        int i1 = a + j * F(int, o, 0x94);
        char* C = F(char*, o, 0xac);
        char* vtx = F(char*, C, 0x2c) + i1 * F(int, C, 0x24);
        F(Vec3f, vtx, 0) = Vec3f(c1.x, c1.y, c1.z);
        Vec4f p2((float)b * F(float, o, 0x9c), (float)j * F(float, o, 0xa0), z0, z0);
        Vec4f c2 = p2;
        int i2 = b + j * F(int, o, 0x94);
        C = F(char*, o, 0xac);
        char* vtx2 = F(char*, C, 0x2c) + i2 * F(int, C, 0x24);
        F(Vec3f, vtx2, 0) = Vec3f(c2.x, c2.y, c2.z);
        if (F(int, o, 0xd0) != 0) {
            char* recA = F(char*, o, 0x90) + i1 * 0xe0 + 8;
            char* recB = F(char*, o, 0x90) + i2 * 0xe0 + 8;
            C = F(char*, o, 0xac);
            char* PA = F(char*, C, 0x2c) + (i1 * F(int, C, 0x24) + F(int, C, 0x40));
            for (int k = 0; k <= 1; k++) {
                if (F(int, recA, k * 4) == 0) {
                    F(char*, recA, k * 4) = PA;
                    break;
                }
            }
            C = F(char*, o, 0xac);
            char* PB = F(char*, C, 0x2c) + (i2 * F(int, C, 0x24) + F(int, C, 0x40));
            for (int k = 0; k <= 1; k++) {
                if (F(int, recB, k * 4) == 0) {
                    F(char*, recB, k * 4) = PB;
                    break;
                }
            }
            for (int k = 0; k <= 1; k++) {
                char* s = F(char*, recA, k * 4);
                if (s)
                    F(Vec3f, s, 0) = t;
            }
            for (int k = 0; k <= 1; k++) {
                char* s = F(char*, recB, k * 4);
                if (s)
                    F(Vec3f, s, 0) = t;
            }
        }
    }
    return 1;
}
