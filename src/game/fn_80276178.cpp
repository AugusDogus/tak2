#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0=0,0x803d5fb8=0,0x803d5fbc=0,0x803d5fc0=0,0x803d5fc4=0,0x803d5fc8=0,0x803d5fcc=0,0x803d5fd0=0,0x803d5fd4=0,0x803d5fd8=0,0x803d5fdc=0,0x803d5fe0=0,0x803d5fe4=0,0x803d5fe8=0,0x803d5fec=0,0x803d5ff0=0,0x803d5ff4=0,0x803d5fe8=0x0,a1+0x40=0,a1+0x44=0,a1+0x48=0
// ppcdiff-run: PPC_POKE=a1+0=0,0x803d5fb8=0,0x803d5fbc=0,0x803d5fc0=0,0x803d5fc4=0,0x803d5fc8=0,0x803d5fcc=0,0x803d5fd0=0,0x803d5fd4=0,0x803d5fd8=0,0x803d5fdc=0,0x803d5fe0=0,0x803d5fe4=0,0x803d5fe8=0,0x803d5fec=0,0x803d5ff0=0,0x803d5ff4=0,0x803d5fe8=0x3f800000,a1+0x40=0,a1+0x44=0,a1+0x48=0
// ppcdiff-run: PPC_POKE=a1+0=0,0x803d5fb8=0,0x803d5fbc=0,0x803d5fc0=0,0x803d5fc4=0,0x803d5fc8=0,0x803d5fcc=0,0x803d5fd0=0,0x803d5fd4=0,0x803d5fd8=0,0x803d5fdc=0,0x803d5fe0=0,0x803d5fe4=0,0x803d5fe8=0,0x803d5fec=0,0x803d5ff0=0,0x803d5ff4=0,0x803d5fe8=0xbf800000,a1+0x40=0,a1+0x44=0,a1+0x48=0
// ppcdiff-run: PPC_POKE=a1+0=0x10,a1+0x40=0x3f800000,a1+0x44=0x40000000,a1+0x48=0x40400000
// ppcdiff-run: PPC_POKE=a1+0=0x10,a1+0x40=0x3f800000,a1+0x44=0x40000000,a1+0x48=0x40400000,0x803d6028=0x3f800000,0x803d602c=0x40000000,0x803d6030=0x40400000
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018CF54(float);   // sqrtf
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
float fn_8018C24C(float, float);   // atan2f
void fn_8000FBA0(F32*, const F32*);   // 16-word copy
void fn_802760F4(F32* a, F32* b, F32* c, F32* d, F32* out);   // in a1=3 a2=3 a3=3 a4=3 out a5=16
extern F32 lbl_803D6038[], lbl_803D5FF8[], lbl_803D5FB8[];
extern F32 lbl_80383244[], lbl_80383248[], lbl_8038324C[], lbl_80406F68[], lbl_80406064[];
}
struct V3 { F32 x, y, z; };
struct M44 { F32 m[16]; };

// Camera view matrix update from the entity o (flags o[2], matrix o+0x10). With flag 0x10 the camera looks from the entity position
// at the reference position of the previous camera (lbl_803D5FF8 translation) with world up; otherwise the entity matrix is turned about
// y by the heading of its position in the camera frame (lbl_803D5FB8). The result goes to lbl_803D6038.
extern "C" void fn_80276178(char* o) {
    F32* M = (F32*)(o + 0x10);
    if (F(unsigned short, o, 2) & 0x10) {
        for (int i = 0; i < 16; i++) lbl_803D6038[i] = M[i];
        PORT_TEMP0(V3, pos);
        pos.x = M[12]; pos.z = M[14]; pos.y = M[13];
        PORT_TEMP0(V3, p2);
        p2 = pos;
        PORT_TEMP0(V3, p3);
        p3 = p2;
        float zero = lbl_80383244[0];
        float one = lbl_80383248[0];
        PORT_TEMP0(V3, up);
        up.x = zero; up.z = zero; up.y = one;
        PORT_TEMP0(V3, q);
        q.x = lbl_803D5FF8[12]; q.y = lbl_803D5FF8[13]; q.z = lbl_803D5FF8[14];
        PORT_TEMP0(V3, d);
        d.x = p3.x - q.x; d.y = p3.y - q.y; d.z = p3.z - q.z;
        PORT_TEMP0(V3, sq);
        sq.x = d.x * d.x; sq.y = d.y * d.y; sq.z = d.z * d.z;
        float len = fn_8018CF54(sq.x + sq.y + sq.z);
        float inv = one / len;
        V3 dn;
        dn.x = d.x * inv; dn.z = d.z * inv; dn.y = d.y * inv;
        PORT_TEMP0(V3, n);
        n.x = -dn.x; n.y = -dn.y; n.z = -dn.z;
        PORT_TEMP0(V3, pr);
        pr.x = up.x * n.x; pr.y = up.y * n.y; pr.z = up.z * n.z;
        float dot = pr.x + pr.y + pr.z;
        PORT_TEMP0(V3, u);
        float tz = n.z * dot, tx = n.x * dot, ty = n.y * dot;
        u.x = up.x - tx; u.y = up.y - ty; u.z = up.z - tz;
        PORT_TEMP0(V3, sq2);
        sq2.x = u.x * u.x; sq2.y = u.y * u.y; sq2.z = u.z * u.z;
        float l2 = fn_8018CF54(sq2.x + sq2.y + sq2.z);
        unsigned lb = *(U32*)&l2;
        unsigned ob = *(U32*)&one;
        unsigned e1 = (lb >> 23) & 0xff;
        bool small = (e1 == 0) || (((ob >> 23) & 0xff) >= e1 + 0x7f);
        if (!small) {
            float i2 = one / l2;
            V3 un;
            un.x = u.x * i2; un.z = u.z * i2; un.y = u.y * i2;
            u = un;
        }
        PORT_TEMP0(V3, right);
        right.x = u.y * n.z - n.y * u.z;
        right.z = u.x * n.y - n.x * u.y;
        right.y = n.x * u.z - u.x * n.z;
        PORT_TEMP0(M44, out);
        fn_802760F4(&right.x, &u.x, &n.x, &p2.x, out.m);
        lbl_803D6038[0] = out.m[0];
        lbl_803D6038[1] = out.m[1];
        lbl_803D6038[2] = out.m[2];
        lbl_803D6038[4] = out.m[4];
        lbl_803D6038[5] = out.m[5];
        lbl_803D6038[6] = out.m[6];
        lbl_803D6038[8] = out.m[8];
        lbl_803D6038[9] = out.m[9];
        lbl_803D6038[10] = out.m[10];
    } else {
        F32* H = lbl_803D5FB8;
        PORT_TEMP0(V3, p);
        p.x = M[12]; p.z = M[14]; p.y = M[13];
        PORT_TEMP0(V3, w);
        w.x = p.x * H[0] + p.y * H[4] + p.z * H[8];
        w.x = w.x + H[12];
        w.y = p.x * H[1] + p.y * H[5] + p.z * H[9];
        w.y = w.y + H[13];
        w.z = p.x * H[2] + p.y * H[6] + p.z * H[10];
        w.z = w.z + H[14];
        float y = -w.x;
        float x = -w.z;
        float z0 = lbl_80383244[0];
        float a;
        if (x == z0) {
            if (y == z0) a = z0;
            else if (!(y <= z0)) a = lbl_80406F68[0] * lbl_8038324C[0];
            else a = -lbl_80406F68[0] * lbl_8038324C[0];
        } else {
            a = fn_8018C24C(y, x);
        }
        float ang = lbl_80406064[0] + a;
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        float zero = lbl_80383244[0];
        float one = lbl_80383248[0];
        F32* G = lbl_803D6038;
        G[0] = c; G[1] = zero; G[2] = -s; G[3] = zero; G[4] = zero; G[6] = zero; G[7] = zero;
        G[9] = zero; G[10] = c; G[11] = zero; G[12] = zero; G[13] = zero; G[14] = zero;
        G[5] = one; G[15] = one; G[8] = s;
        PORT_TEMP0(M44, N);
        float ns = -s;
        N.m[3] = zero; N.m[7] = zero; N.m[11] = zero;
        N.m[0] = M[0] * c + M[2] * s;
        N.m[2] = M[0] * ns + M[2] * c;
        N.m[1] = M[1];
        N.m[4] = M[4] * c + M[6] * s;
        N.m[6] = M[4] * ns + M[6] * c;
        N.m[5] = M[5];
        N.m[8] = M[8] * c + M[10] * s;
        N.m[10] = M[8] * ns + M[10] * c;
        N.m[9] = M[9];
        N.m[12] = M[12] * c + M[14] * s;
        N.m[14] = M[12] * ns + M[14] * c;
        N.m[13] = M[13];
        N.m[15] = one;
        fn_8000FBA0(G, N.m);
        G[14] = p.z; G[12] = p.x; G[13] = p.y;
    }
}
