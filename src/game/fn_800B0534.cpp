// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.5 PPC_POKE=a1+0x60=0,a1+0x80=0x3f800000,a1+0x84=0x40000000,a1+0x88=0x40400000,a1+0x8c=0x40800000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=f1=1e-20 PPC_POKE=a1+0x84=0,a1+0x8c=0,a1+0xb4=0,a1+0x44=0,a1+0x60=0x0DA24260,a1+0x80=0x3f800000,a1+0x88=0,a1+0xb0=0,a1+0xb8=0
// ppcdiff-run: PPC_ARGS=f1=1e-20 PPC_POKE=a1+0x84=0,a1+0x8c=0,a1+0xb4=0,a1+0x44=0,a1+0x60=0x0DA24260,a1+0x80=0xbf800000,a1+0x88=0,a1+0xb0=0,a1+0xb8=0
// ppcdiff-run: PPC_ARGS=f1=1e-20 PPC_POKE=a1+0x84=0,a1+0x8c=0,a1+0xb4=0,a1+0x44=0,a1+0x60=0x0DA24260,a1+0x80=0,a1+0x88=0,a1+0xb0=0,a1+0xb8=0
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018CF54(float);   // sqrtf
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
float fn_8018C24C(float, float);   // atan2f
extern F32 lbl_8035B704[], lbl_8035B708[], lbl_8035B70C[], lbl_8035B710[], lbl_8035B714[], lbl_8035B718[];
extern F32 lbl_80406F6C[], lbl_80406F68[];
extern F32 lbl_804050B4[], lbl_804050B8[], lbl_804050BC[], lbl_804050C0[];
}

// Ground vehicle step in the XZ plane. Fields: speed limit +0x54, flat-speed limit +0x58, mode +0x60, velocity +0x64/+0x68,
// acceleration +0x6c/+0x70, speed +0x74, heading +0x78, heading dir +0x80/+0x84, wish dir +0x88/+0x8c, external accel +0xb0/+0xb4.
extern "C" void fn_800B0534(char* p, float dt) {
    float zero = lbl_8035B704[0];
    if (dt == zero) return;
    float mode = F(float, p, 0x60);
    if (mode == zero) {
        float k = lbl_80406F6C[0] * lbl_8035B708[0];
        float kk = k * k * dt;
        float dx = F(float, p, 0x80);
        float tx = dx * kk;
        float ty = F(float, p, 0x84) * kk;
        float m3 = lbl_8035B70C[0];
        float c2 = m3 + m3;
        float den = (k * c2 + kk) * dt + lbl_8035B710[0];
        float inv = lbl_8035B710[0] / den;
        float wx = F(float, p, 0x88) - tx;
        float wy = F(float, p, 0x8c) - ty;
        F(float, p, 0x6c) = wx * inv;
        F(float, p, 0x70) = wy * inv;
        float ax = F(float, p, 0x6c) * dt;
        float ay = F(float, p, 0x70) * dt;
        F(float, p, 0x64) = dx + ax;
        F(float, p, 0x68) = F(float, p, 0x84) + ay;
        F(float, p, 0x74) = fn_8018CF54(F(float, p, 0x68) * F(float, p, 0x68) + F(float, p, 0x64) * F(float, p, 0x64));
        return;
    }
    float ng = -F(float, p, 0x44);
    float dx = F(float, p, 0x80);
    float gx = dx * ng;
    float gy = F(float, p, 0x84) * ng;
    float wx = zero;
    float wy = mode * lbl_8035B714[0];
    float dd = dx * dx;
    float dy = F(float, p, 0x84);
    float d2 = dy * dy + dd;
    float bx, by, cx, cy;
    float px = 0, py = 0;
    float nx0 = F(float, p, 0x88);
    float ny0 = F(float, p, 0x8c);
    bool have = false;
    if (d2 != zero && (ny0 * ny0 + nx0 * nx0) != zero) {
        have = true;
        float dy2 = F(float, p, 0x84);
        float dot = dx * nx0 + dy2 * ny0;
        float inv = lbl_8035B710[0] / (dy2 * dy2 + dd);
        float qx0 = dx * dot;
        float qy0 = dy2 * dot;
        float sc = lbl_804050B8[0];
        px = qx0 * inv;
        py = qy0 * inv;
        bx = px * sc;
        by = py * sc;
        float rx = dy2;
        float ry = -dx;
        float dot2 = rx * nx0 + (ry * ny0);
        float inv2 = lbl_8035B710[0] / (ry * ry + rx * rx);
        float s2 = lbl_804050C0[0];
        cx = rx * dot2 * inv2 * s2;
        cy = ry * dot2 * inv2 * s2;
        if (d2 > F(float, p, 0x58) && (py * dy2 + px * dx) > zero) {
            float m = lbl_804050BC[0];
            bx = px * m;
            by = py * m;
        }
    } else {
        bx = zero; by = zero; cx = zero; cy = zero;
    }
    float ex = ((((gx + wx) + bx) + cx) + F(float, p, 0xb0));
    float ey = ((((gy + wy) + by) + cy) + F(float, p, 0xb4));
    float len;
    if (d2 == zero || (F(unsigned, p, 0xb8) & 0x20000000) == 0) {
        len = lbl_804050B4[0];
    } else {
        len = fn_8018CF54(F(float, p, 0x84) * F(float, p, 0x84) + F(float, p, 0x80) * F(float, p, 0x80));
        float f = lbl_804050B4[0] / len;
        F(float, p, 0x80) = F(float, p, 0x80) * f;
        F(float, p, 0x84) = F(float, p, 0x84) * f;
    }
    float ox = F(float, p, 0x88) + ex * dt;
    float oy = F(float, p, 0x8c) + ey * dt;
    float f9 = len / lbl_804050B4[0];
    float d0 = F(float, p, 0x80);
    float d1 = F(float, p, 0x84);
    F(float, p, 0x6c) = ox;
    F(float, p, 0x70) = oy;
    float ax = F(float, p, 0x6c) * dt;
    F(float, p, 0x80) = d0 * f9;
    float ay = F(float, p, 0x70) * dt;
    F(float, p, 0x64) = d0 + ax;
    F(float, p, 0x68) = d1 + ay;
    F(float, p, 0x84) = F(float, p, 0x84) * f9;
    F(float, p, 0x64) = F(float, p, 0x64) * f9;
    F(float, p, 0x68) = F(float, p, 0x68) * f9;
    float vy2 = F(float, p, 0x68) * F(float, p, 0x68);
    F(float, p, 0x74) = fn_8018CF54(F(float, p, 0x64) * F(float, p, 0x64) + vy2);
    float vx = F(float, p, 0x64);
    float nvy = -F(float, p, 0x68);
    float h;
    if (nvy == zero) {
        if (vx == zero) h = zero;
        else if (vx > zero) h = lbl_80406F68[0] * lbl_8035B718[0];
        else h = -lbl_80406F68[0] * lbl_8035B718[0];
    } else {
        h = fn_8018C24C(vx, nvy);
    }
    F(float, p, 0x78) = h;
    if (!(F(float, p, 0x74) > F(float, p, 0x54))) return;
    F(float, p, 0x74) = F(float, p, 0x54);
    F(float, p, 0x64) = fn_8018D424(h) * F(float, p, 0x74);
    float cs = -fn_8018D25C(F(float, p, 0x78)) * F(float, p, 0x74);
    F(float, p, 0x68) = cs;
    if (F(float, p, 0x74) == zero) return;
    float qx = F(float, p, 0x64);
    float ax2 = F(float, p, 0x6c);
    float ay2 = F(float, p, 0x70);
    float inv3 = lbl_8035B710[0] / (qx * qx + cs * cs);
    float dot3 = qx * ax2 + cs * ay2;
    F(float, p, 0x6c) = ax2 - qx * dot3 * inv3;
    F(float, p, 0x70) = ay2 - cs * dot3 * inv3;
}
