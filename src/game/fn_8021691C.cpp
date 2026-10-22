#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
extern "C" {
extern U32 lbl_803D5268[];   // frame time (ms)
extern F32 lbl_80406F88;        // degrees -> radians
extern char lbl_803D6148[];
extern const char lbl_8037F194[], lbl_8037F1AC[];
float fn_8018D424(float);
float fn_8018D25C(float);
float fn_8018CF54(float);
int fn_8018E650(char*, const char*, ...);   // out a1=16
void fn_802D7018(void*, const char*);       // set text
void fn_802D2A60(void*);
void fn_8021428C(char*, F32*, char*, int);
}
struct Stick { char pad[0xc]; VS5(s) virtual void Read(F32*, F32*, F32*, F32*, F32*); };

// Orbit camera update: p+0x20 pitch (clamped +-89.9), p+0x24 yaw, p+0x28/0x2c input gains, p+0x14 position (moved along the
// view basis by the stick axes), p+0x30 / p+0x21c debug text widgets shown when p+0x408 is set.
extern "C" void fn_8021691C(char* p, int arg) {
    float tick = (float)lbl_803D5268[0] * 0.001f;
    float e0;
    float e1;
    float e2;
    float e3;
    float e4;
    ((Stick*)p)->Read(&e0, &e1, &e2, &e3, &e4);
    F(float, p, 0x20) = F(float, p, 0x20) + tick * (F(float, p, 0x2c) * e3);
    float sx = tick * (F(float, p, 0x28) * e0);
    float sy = tick * (F(float, p, 0x28) * e1);
    float sz = tick * (F(float, p, 0x28) * e2);
    float yaw = tick * (F(float, p, 0x2c) * e4);
    if (!(F(float, p, 0x20) <= 89.9f)) F(float, p, 0x20) = 89.9f;
    if (!(F(float, p, 0x20) >= -89.9f)) F(float, p, 0x20) = -89.9f;
    F(float, p, 0x24) = F(float, p, 0x24) + yaw;
    float a = F(float, p, 0x20) * lbl_80406F88;
    float sa = fn_8018D424(a);
    float ca = fn_8018D25C(a);
    float b = F(float, p, 0x24) * lbl_80406F88;
    float sb = fn_8018D424(b);
    float cb = fn_8018D25C(b);
    // M1 row 2 = (0, -sa, ca); M2 = [cb 0 -sb; 0 1 0; sb 0 cb]
    float fx = 0.0f * cb + (-sa) * 0.0f + ca * sb;
    float fy = 0.0f * 0.0f + (-sa) * 1.0f + ca * 0.0f;
    float fz = 0.0f * (-sb) + (-sa) * 0.0f + ca * cb;
    float rx = cb, ry = 0.0f, rz = -sb;
    // up = cross(R, F)
    float ux = ry * fz - fy * rz;
    float uy = fx * rz - rx * fz;
    float uz = rx * fy - fx * ry;
    float inv = 1.0f / fn_8018CF54(ux * ux + uy * uy + uz * uz);
    float dz = -sz;
    float dx = fx * sx + rx * sy + ux * inv * dz;
    float dy = fy * sx + ry * sy + uy * inv * dz;
    float dw = fz * sx + rz * sy + uz * inv * dz;
    char* pos = p + 0x14;
    F(float, p, 0x14) = F(float, p, 0x14) + dx;
    F(float, pos, 4) = F(float, pos, 4) + dy;
    F(float, pos, 8) = F(float, pos, 8) + dw;
    float tgt[3];
    tgt[0] = fx + F(float, p, 0x14);
    tgt[1] = fy + F(float, pos, 4);
    tgt[2] = fz + F(float, pos, 8);
    fn_8021428C(pos, tgt, lbl_803D6148, arg);
    if (F(int, p, 0x408) != 0) {
        char buf[64];
        fn_8018E650(buf, lbl_8037F194, F(float, p, 0x14), F(float, pos, 4), F(float, pos, 8));
        fn_802D7018(p + 0x30, buf);
        fn_802D2A60(p + 0x30);
        fn_8018E650(buf, lbl_8037F1AC, tgt[0], tgt[1], tgt[2]);
        fn_802D7018(p + 0x21c, buf);
        fn_802D2A60(p + 0x21c);
    }
}
