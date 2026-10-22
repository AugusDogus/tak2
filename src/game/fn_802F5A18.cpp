#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a4=0
// ppcdiff-run: PPC_POKE=0x80406390=0x3f800000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0
// ppcdiff-run: PPC_POKE=0x80406390=0x3f800000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=15
// ppcdiff-run: PPC_POKE=0x80406390=0x3f800000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=3
// ppcdiff-run: PPC_POKE=0x80406390=0x42c80000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=1
// ppcdiff-run: PPC_POKE=0x80406390=0x42c80000,0x80406394=0,a1+0x20=0x3f000000,a1+8=0,a1+0xc=0,a1+0x10=0,a2+0=0x3fc00000,a2+4=0,a2+8=0,a3+0=0x3f800000,a3+8=0,a1+4=0x90000000,0x90000068=5
// ppcdiff-plain: off random segment lengths make the subdivision loop run to the step limit in most plain trials
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018CF54(float);   // sqrtf
void fn_802F68A8(char*, char*);     // release a finished chunk (r4 = the chunk; PORT proto_asm 2026-10-06)
char* fn_802F67DC(char*);    // new chunk
void fn_802F6154(char*, F32*, F32*, F32*, F32*);   // in a2=3 a3=3 a4=3 a5=3
void fn_80307E5C(char*, int, F32*, F32*, float);   // in a3=3 a4=3 (write a vertex pair)
void fn_802C0C7C(char*);     // lock vertex buffer
void fn_802C0E3C(char*);     // unlock
extern F32 lbl_8038A538[], lbl_8038A53C[], lbl_8038A540[];
extern F32 lbl_80406390[], lbl_80406394[], lbl_8040638C[], lbl_80405968[], lbl_80404870[];
}
struct V3 { F32 x, y, z; };

// Ribbon trail: appends the point pos (heading dir, flattened to the XZ plane) to the ribbon r (+0 owner, +4 chunk, +8 last pos,
// +0x14 last dir, +0x20 length since the last cut). Segments of length lbl_80406390 are emitted into chunks of 16 vertex pairs.
// node == 0 ends the ribbon.
extern "C" void fn_802F5A18(char* r, F32* pos, F32* dir, char* node) {
    if (node == 0) {
        char* c = F(char*, r, 4);
        if (c == 0) return;
        F(unsigned char, c, 0x78) = F(unsigned char, c, 0x78) - 1;
        c = F(char*, r, 4);
        if (F(int, c, 0x68) == 1) fn_802F68A8(F(char*, r, 0), c);
        F(char*, r, 4) = node;
        return;
    }
    PORT_TEMP0(V3, d);
    PORT_TEMP0(V3, sq);
    PORT_TEMP0(V3, v18);
    PORT_TEMP0(V3, v28);
    PORT_TEMP0(V3, v38);
    PORT_TEMP0(V3, v48);
    d.x = pos[0] - F(float, r, 8);
    d.y = pos[1] - F(float, r, 0xc);
    d.z = pos[2] - F(float, r, 0x10);
    sq.x = d.x * d.x; sq.z = d.z * d.z; sq.y = d.y * d.y;
    float dist2 = sq.x + sq.y + sq.z;
    if (OLt(dist2, lbl_80406394[0])) return;
    float zero = lbl_8038A538[0];
    v18.y = zero;
    v18.z = dir[2] * dir[2];
    float dx2 = dir[0] * dir[0];
    dir[1] = zero;
    v18.x = dx2;
    float s = dx2 + v18.y + v18.z;
    if (OLt(FcNan(s) ? s : (s < 0 ? -s : s), lbl_8038A53C[0])) return;
    v28.x = dx2; v28.z = v18.z; v28.y = zero;
    float len = fn_8018CF54(dx2 + v28.y + v28.z);
    float inv = lbl_8038A540[0] / len;
    v38.x = dir[0] * inv; v38.z = dir[2] * inv; v38.y = dir[1] * inv;
    dir[0] = v38.x; dir[1] = v38.y; dir[2] = v38.z;
    v28 = v38;
    char* c = F(char*, r, 4);
    if (c == 0) {
        c = fn_802F67DC(F(char*, r, 0));
        F(char*, r, 4) = c;
        F(unsigned char, c, 0x78) = F(unsigned char, c, 0x78) + 1;
        fn_802F6154(r, pos, dir, &v18.x, &v28.x);
        c = F(char*, r, 4);
        int n = F(int, c, 0x68);
        F(int, c, 0x68) = n + 1;
        fn_80307E5C(c, n + n, &v18.x, &v28.x, zero);
        F(float, r, 8) = pos[0]; F(float, r, 0xc) = pos[1]; F(float, r, 0x10) = pos[2];
        F(float, r, 0x14) = dir[0]; F(float, r, 0x18) = dir[1]; F(float, r, 0x1c) = dir[2];
        F(float, r, 0x20) = zero;
        return;
    }
    float prev = F(float, r, 0x20);
    float seg = fn_8018CF54(dist2);
    F(float, r, 0x20) = F(float, r, 0x20) + seg;
    float L = lbl_80406390[0];
    if (OGt(F(float, r, 0x20), L)) {
        for (;;) {
            float t = (L - prev) / (F(float, r, 0x20) - prev);
            V3 e;
            e.y = pos[1] - F(float, r, 0xc);
            e.z = pos[2] - F(float, r, 0x10);
            e.x = pos[0] - F(float, r, 8);
            PORT_TEMP0(V3, s1);
            s1.x = e.x * t; s1.y = e.y * t; s1.z = e.z * t;
            v18.x = F(float, r, 8) + s1.x;
            v18.y = F(float, r, 0xc) + s1.y;
            v18.z = F(float, r, 0x10) + s1.z;
            V3 g;
            g.x = dir[0] - F(float, r, 0x14);
            g.y = dir[1] - F(float, r, 0x18);
            g.z = dir[2] - F(float, r, 0x1c);
            v48.x = g.x * t; v48.y = g.y * t; v48.z = g.z * t;
            PORT_TEMP0(V3, nd);
            nd.x = F(float, r, 0x14) + v48.x;
            nd.y = F(float, r, 0x18) + v48.y;
            nd.z = F(float, r, 0x1c) + v48.z;
            PORT_TEMP0(V3, nd2);
            nd2.x = nd.x * nd.x; nd2.y = nd.y * nd.y; nd2.z = nd.z * nd.z;
            float l2 = fn_8018CF54(nd2.x + nd2.y + nd2.z);
            float i2 = lbl_8038A540[0] / l2;
            v28.x = nd.x * i2; v28.z = nd.z * i2; v28.y = nd.y * i2;
            fn_802F6154(r, &v18.x, &v28.x, &v38.x, &v48.x);
            c = F(char*, r, 4);
            int n = F(int, c, 0x68);
            F(int, c, 0x68) = n + 1;
            fn_80307E5C(c, n + n, &v38.x, &v48.x, lbl_80406390[0]);
            c = F(char*, r, 4);
            if (F(int, c, 0x68) == 16) {
                F(unsigned char, c, 0x78) = F(unsigned char, c, 0x78) - 1;
                char* c2 = fn_802F67DC(F(char*, r, 0));
                F(char*, r, 4) = c2;
                F(unsigned char, c2, 0x78) = F(unsigned char, c2, 0x78) + 1;
                c = F(char*, r, 4);
                int m = F(int, c, 0x68);
                F(int, c, 0x68) = m + 1;
                fn_80307E5C(c, m + m, &v38.x, &v48.x, zero);
            }
            float one = lbl_80406390[0];
            F(float, r, 0x20) = F(float, r, 0x20) - one;
            F(float, r, 8) = v18.x; F(float, r, 0xc) = v18.y; F(float, r, 0x10) = v18.z;
            F(float, r, 0x14) = v28.x; F(float, r, 0x18) = v28.y; F(float, r, 0x1c) = v28.z;
            if (!OGt(F(float, r, 0x20), one)) break;
        }
    }
    float acc = F(float, r, 0x20);
    fn_802F6154(r, pos, dir, &v18.x, &v28.x);
    c = F(char*, r, 4);
    int n = F(int, c, 0x68);
    if (n == 1) {
        F(int, c, 0x68) = 2;
        fn_80307E5C(c, 2, &v18.x, &v28.x, acc);
    } else {
        int k = (n - 1) * 2;
        char* vb = c + 0x48;
        fn_802C0C7C(vb);
        char* o = F(char*, c, 0x48);
        F(int, F(char*, o, 0x2c), k * F(int, o, 0x24) + F(int, o, 0x38)) = F(int, c, 0x70);
        o = F(char*, c, 0x48);
        F(int, F(char*, o, 0x2c), (k + 1) * F(int, o, 0x24) + F(int, o, 0x38)) = F(int, c, 0x70);
        o = F(char*, c, 0x48);
        {
            char* q = F(char*, o, 0x2c) + k * F(int, o, 0x24);
            F(float, q, 0) = v18.x; F(float, q, 4) = v18.y; F(float, q, 8) = v18.z;
        }
        o = F(char*, c, 0x48);
        {
            char* q = F(char*, o, 0x2c) + (k + 1) * F(int, o, 0x24);
            F(float, q, 0) = v28.x; F(float, q, 4) = v28.y; F(float, q, 8) = v28.z;
        }
        float a0 = lbl_8038A540[0];
        float b0 = lbl_8038A538[0];
        float vv = acc * lbl_8040638C[0] * lbl_80405968[0] + lbl_80404870[n - 1];
        o = F(char*, c, 0x48);
        {
            char* q = F(char*, o, 0x2c) + k * F(int, o, 0x24) + F(int, o, 0x44);
            F(float, q, 0) = a0; F(float, q, 4) = vv;
        }
        o = F(char*, c, 0x48);
        {
            char* q = F(char*, o, 0x2c) + (k + 1) * F(int, o, 0x24) + F(int, o, 0x44);
            F(float, q, 0) = b0; F(float, q, 4) = a0;
        }
        fn_802C0E3C(vb);
    }
    F(float, r, 8) = pos[0]; F(float, r, 0xc) = pos[1]; F(float, r, 0x10) = pos[2];
    F(float, r, 0x14) = dir[0]; F(float, r, 0x18) = dir[1]; F(float, r, 0x1c) = dir[2];
}
