// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
// Resets the float (owner of s) to the origin: position (+0x34) zero, orientation (+0x40) rebuilt from the (now
// zero) Euler angles at +0x34 (i.e. identity), velocities (+0x64, +0x70), heading (+0x36c) and the state's
// +0xce0 cleared.
extern "C" void fn_8016B6F4(char* s)
{
    char* own = F(GP(char), s, 0);
    F(F32, own, 0x34) = 0.0f;
    F(F32, own, 0x3c) = 0.0f;
    F(F32, own, 0x38) = 0.0f;
    own = F(GP(char), s, 0);
    float a = F(F32, own, 0x34);
    float sa = fn_8018D424(a), ca = fn_8018D25C(a);
    float b = F(F32, own, 0x38);
    float sb = fn_8018D424(b), cb = fn_8018D25C(b);
    float c = F(F32, own, 0x3c);
    float sc = fn_8018D424(c), cc = fn_8018D25C(c);
    F32* m = (F32*)(own + 0x40);
    m[0] = cb * cc;
    m[1] = sc;
    m[2] = -sb * cc;
    m[3] = (-ca * cb) * sc + sa * sb;
    m[4] = ca * cc;
    m[5] = (ca * sb) * sc + sa * cb;
    m[6] = (sa * cb) * sc + ca * sb;
    m[7] = -sa * cc;
    m[8] = (-sa * sb) * sc + ca * cb;
    own = F(GP(char), s, 0);
    F(F32, own, 0x64) = 0.0f; F(F32, own, 0x6c) = 0.0f; F(F32, own, 0x68) = 0.0f;
    own = F(GP(char), s, 0);
    F(F32, own, 0x70) = 0.0f; F(F32, own, 0x78) = 0.0f; F(F32, own, 0x74) = 0.0f;
    F(F32, F(GP(char), s, 0), 0x36c) = 0.0f;
    F(F32, s, 0xce0) = 0.0f;
}
