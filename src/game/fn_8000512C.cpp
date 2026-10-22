#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern char lbl_80345358[]; extern float lbl_8034530C[], lbl_80345310[]; }
extern "C" char* fn_8000512C(char* p) {
    F(void*, p, 0xc) = lbl_80345358;
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(int, p, 0x8) = 0;
    F(int, p, 0x10) = 0;
    F(int, p, 0x14) = 0;
    float z = lbl_8034530C[0];
    float o = lbl_80345310[0];
    F(Vec3f, p, 0x48).Set(z, o, z);
    F(Vec3f, p, 0x24).Set(z, z, z);
    F(Vec3f, p, 0x18).Set(z, z, z);
    F(float, p, 0x40) = z;
    F(int, p, 0x44) = 0;
    F(float, p, 0x30) = z;
    F(float, p, 0x34) = z;
    F(float, p, 0x38) = z;
    F(float, p, 0x3c) = z;
    return p;
}
