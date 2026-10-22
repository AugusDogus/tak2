#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x88=0x40c00000,a1+0x84=0x41200000,a1+0x8=0,a1+0x38=100,a1+0x3c=3
// ppcdiff-run: PPC_POKE=a1+0x8=0,a1+0x38=100,a1+0x3c=3
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8018CF54(float);   // sqrtf
struct Ret3 { F32 x, y, z; };   // 3-float result returned by value (the callee's definition)
Ret3 fn_802A49D8(const F32* a, const F32* b);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3  (edge perpendicular, 3 floats)
extern F32 lbl_80384100[], lbl_80384104[], lbl_80384108[], lbl_8038410C[], lbl_80384118[], lbl_8038411C[], lbl_80384120[];
}
struct V3 { F32 x, y, z; };
struct Rec { S32 w[12]; };   // 0x30-byte trail vertex record

// Trail builder: segment a->b (0x30-byte vertex records, position +0, direction +0xc, colour +0x18, u/v +0x24/+0x28) is
// subdivided and appended to the ring buffer (p+0x34 base, p+0x38 size, p+0x3c cursor) along a cubic Bezier whose control points
// are a+tangent/b-tangent.
extern "C" void fn_802A3FD0(char* p, char* a, char* b) {
    if (F(U16, p, 8) & 0x100) return;
    if (!(F(float, a, 0x28) > lbl_80384100[0])) return;
    float minseg = lbl_80384104[0];
    float far = lbl_80384108[0];
    float lod = F(float, p, 0x88);
    if (lod > far) {
        float span = F(float, p, 0x84) - far;
        minseg = (lod - far) / span * far + minseg;
    }
    PORT_TEMP0(V3, d);
    PORT_TEMP0(V3, sq);
    d.x = F(float, b, 0) - F(float, a, 0);
    d.y = F(float, b, 4) - F(float, a, 4);
    d.z = F(float, b, 8) - F(float, a, 8);
    sq.x = d.x * d.x; sq.y = d.y * d.y; sq.z = d.z * d.z;
    float dist2 = sq.x + sq.y + sq.z;
    if (!(dist2 > minseg * minseg)) return;
    PORT_TEMP0(V3, ta);
    PORT_TEMP0(V3, tb);
    *(Ret3*)(&ta.x) = fn_802A49D8((F32*)a, (F32*)b);
    *(Ret3*)(&tb.x) = fn_802A49D8((F32*)b, (F32*)a);
    float len = fn_8018CF54(dist2);
    float cnt = len / minseg;
    float k = len * lbl_8038410C[0];
    ta.x = ta.x * k; ta.y = ta.y * k; ta.z = ta.z * k;
    tb.x = tb.x * k; tb.y = tb.y * k; tb.z = tb.z * k;
    int n = (int)cnt;
    V3 p1;
    p1.x = F(float, a, 0) + ta.x; p1.z = F(float, a, 8) + ta.z; p1.y = F(float, a, 4) + ta.y;
    V3 p2;
    p2.x = F(float, b, 0) + tb.x; p2.y = F(float, b, 4) + tb.y; p2.z = F(float, b, 8) + tb.z;
    int lim = F(int, p, 0x38) - 2;
    if (n > lim) n = lim;
    float step = lbl_80384118[0] / (float)(n + 1);
    V3 dv;
    dv.x = F(float, b, 0xc) - F(float, a, 0xc);
    dv.y = F(float, b, 0x10) - F(float, a, 0x10);
    dv.z = F(float, b, 0x14) - F(float, a, 0x14);
    V3 sv;
    sv.x = dv.x * step; sv.y = dv.y * step; sv.z = dv.z * step;
    float du = (F(float, b, 0x24) - F(float, a, 0x24)) * step;
    float dw = (F(float, b, 0x28) - F(float, a, 0x28)) * step;
    PORT_TEMP0(Rec, last);
    last = F(Rec, b, 0);
    float t = step;
    V3 cur;
    cur.x = F(float, a, 0xc) + sv.x; cur.y = F(float, a, 0x10) + sv.y; cur.z = F(float, a, 0x14) + sv.z;
    float u = F(float, a, 0x24) + du;
    float w = F(float, a, 0x28) + dw;
    if (n > 0) {
        float one = lbl_80384118[0];
        float col = lbl_8038411C[0];
        float three = lbl_80384120[0];
        for (int i = n; i != 0; i--) {
            char* base = F(char*, p, 0x34);
            char* rec = base + F(int, p, 0x3c) * 0x30;
            F(float, rec, 0xc) = cur.x; F(float, rec, 0x10) = cur.y; F(float, rec, 0x14) = cur.z;
            V3 q;
            q.x = F(float, rec, 0xc) * F(float, rec, 0xc);
            q.y = F(float, rec, 0x10) * F(float, rec, 0x10);
            q.z = F(float, rec, 0x14) * F(float, rec, 0x14);
            float l = fn_8018CF54(q.x + q.y + q.z);
            float inv = one / l;
            float nx = F(float, rec, 0xc) * inv;
            float nz = F(float, rec, 0x14) * inv;
            float ny = F(float, rec, 0x10) * inv;
            float omt = one - t;
            float o2 = omt * omt;
            float b0 = o2 * omt;
            float b1 = o2 * (t * three);
            float t2 = t * t;
            float b2 = omt * (t2 * three);
            float b3 = t2 * t;
            F(float, rec, 0xc) = nx; F(float, rec, 0x14) = nz; F(float, rec, 0x10) = ny;
            t = t + step;
            F(float, rec, 0x24) = u;
            F(float, rec, 0x28) = w;
            u = u + du;
            F(float, rec, 0x18) = col;
            w = w + dw;
            F(float, rec, 0) = F(float, a, 0) * b0;
            F(float, rec, 4) = F(float, a, 4) * b0;
            F(float, rec, 8) = F(float, a, 8) * b0;
            PORT_TEMP0(V3, m1);
            m1.x = p1.x * b1; m1.y = p1.y * b1; m1.z = p1.z * b1;
            F(float, rec, 0) = F(float, rec, 0) + m1.x;
            F(float, rec, 4) = F(float, rec, 4) + m1.y;
            F(float, rec, 8) = F(float, rec, 8) + m1.z;
            PORT_TEMP0(V3, m2);
            m2.x = p2.x * b2; m2.y = p2.y * b2; m2.z = p2.z * b2;
            F(float, rec, 0) = F(float, rec, 0) + m2.x;
            F(float, rec, 4) = F(float, rec, 4) + m2.y;
            F(float, rec, 8) = F(float, rec, 8) + m2.z;
            PORT_TEMP0(V3, m3);
            m3.x = F(float, &last, 0) * b3; m3.y = F(float, &last, 4) * b3; m3.z = F(float, &last, 8) * b3;
            F(float, rec, 0) = F(float, rec, 0) + m3.x;
            F(float, rec, 4) = F(float, rec, 4) + m3.y;
            F(float, rec, 8) = F(float, rec, 8) + m3.z;
            cur.x = cur.x + sv.x; cur.y = cur.y + sv.y; cur.z = cur.z + sv.z;
            int c = F(int, p, 0x3c) + 1;
            F(int, p, 0x3c) = c;
            if (!(c < F(int, p, 0x38))) F(int, p, 0x3c) = 0;
        }
    }
    F(Rec, F(char*, p, 0x34) + F(int, p, 0x3c) * 0x30, 0) = last;
}
