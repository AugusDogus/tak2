#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slot { Vec3f v; F32 pad; };
struct PathObj {
    char pad[0x14];
    virtual void Q0();
    virtual Vec3f Q1(float t);
    virtual Vec3f Q2(float t);
};
struct Ent {
    virtual void Q0();
    virtual void Q1();
    virtual void Q2();
    virtual void Q3(void* s);
};
extern "C" {
extern const F32 lbl_8038A2CC[];
extern const F32 lbl_8038A2D0[];
extern const F32 lbl_8038A2D4[];
extern const F32 lbl_8038A2D8[];
extern const F32 lbl_8038A2DC[];
extern Vec3f lbl_803D6148;
float fn_8020CA60(void);
float fn_8020CAB0(void);
float fn_802F149C(void*, void*, float, float, float, float);  // in a1=3 out a2=1
void fn_802EEE64(void*, void*, int);
float fn_8018CF54(float);
void fn_802F12E4(void*, void*, void*);  // in a1=3 a2=3
void fn_802F4530(void*, int);
}
static inline Vec3f XfA(const Vec3f& v, const F32* M)
{
    float x = v.y * M[4];
    x = v.x * M[0] + x;
    x = v.z * M[8] + x;
    float y = v.y * M[5];
    y = v.x * M[1] + y;
    y = v.z * M[9] + y;
    float z = v.y * M[6];
    z = v.x * M[2] + z;
    z = v.z * M[10] + z;
    return Vec3f(x + M[12], y + M[13], z + M[14]);
}
extern "C" void fn_802EF760(char* A, char* T, char* S)
{
    F(unsigned short, S, 2) = F(unsigned short, S, 2) & 0xfffe;
    Slot sl[3];
    Vec3f& P = sl[0].v;
    Vec3f& Q = sl[1].v;
    Vec3f& V = sl[2].v;
    float t;
    if (F(PathObj*, T, 0x54)) {
        float r = fn_8020CA60();
        float K = lbl_8038A2CC[0];
        t = (r + F(float, T, 0x38)) * K + K;
        t = t * F(float, T, 0x48) + F(float, T, 0x40);
        F(float, S, 0x1b8) = t;
        PathObj* po = F(PathObj*, T, 0x54);
        Vec3f Q1v = po->Q1(t);
        P = Q1v;
        float s = fn_8020CAB0();
        float sc = F(float, T, 0x44) * s;
        Vec3f D = po->Q2(t);
        Vec3f G = lbl_803D6148;
        Vec3f C(D.y * G.z - G.y * D.z, G.x * D.z - D.x * G.z, D.x * G.y - G.x * D.y);
        Q = C;
        Vec3f R = Q * sc;
        P = P + R;
        V = P;
        F(float, S, 0x8c) = lbl_8038A2D0[0];
    } else {
        P = F(Vec3f, F(char*, T, 0), 0x34);
        float r = fn_8020CA60();
        float K = lbl_8038A2CC[0];
        t = (r + F(float, T, 0x38)) * K + K;
        float f0 = F(float, T, 0x48) * t;
        Vec3f V1 = F(Vec3f, T, 0x20) * f0;
        P = P + V1;
        float s = F(float, T, 0x44);
        t = t * s;
        t = t * lbl_8038A2D4[0] + s;
        Q = P;
        float r2 = fn_8020CAB0();
        float f1 = r2 * t;
        Vec3f V2 = F(Vec3f, T, 0x2c) * f1;
        P = P + V2;
        Q = P;
        V = V2;
    }
    unsigned short hh;
    float h = fn_802F149C(&Q, &hh, P.x, P.z, lbl_8038A2D8[0], lbl_8038A2CC[0]);
    P.y = h + F(float, F(char*, S, 0x1b4), 8);
    fn_802EEE64(A, S, hh);
    float a = fn_8020CAB0();
    float b = fn_8020CAB0();
    float c0 = lbl_8038A2D0[0];
    Vec3f W(a, c0, b);
    float len = fn_8018CF54((W * W).Ref().Sum());
    float inv = lbl_8038A2DC[0] / len;
    Vec3f N = W * inv;
    fn_802F12E4(&Q, &N, S + 0x10);
    F(Vec3f, S, 0x40) = P;
    fn_802F4530(S + 0x100, 1);
    if (F(unsigned char, S, 1) & 0x20) {
        F(Ent*, S, 0x78)->Q3(S);
    } else {
        char* m;
        if (!(F(unsigned short, S, 2) & 4))
            m = F(char*, S, 0x78);
        else {
            char* q = F(char*, S, 0x78);
            if (c0 < F(float, q, 8))
                m = F(char*, q, 0);
            else if (c0 < F(float, q, 0xc))
                m = F(char*, q, 4);
            else
                m = F(char*, q, 8);
        }
        if (m) {
            Vec3f v = F(Vec3f, m, 4);
            Vec3f w = XfA(v, (const F32*)(S + 0x10));
            F(Vec3f, S, 0x50) = w;
            float rad = F(float, S, 0x5c);
            Vec3f lo(F(float, S, 0x50) - rad, F(float, S, 0x54) - rad, F(float, S, 0x58) - rad);
            F(Vec3f, S, 0x60) = lo;
            Vec3f hi(F(float, S, 0x50) + rad, F(float, S, 0x54) + rad, F(float, S, 0x58) + rad);
            F(Vec3f, S, 0x6c) = hi;
        }
    }
}
