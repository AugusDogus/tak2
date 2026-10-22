#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a3=0 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
// ppcdiff-run: PPC_RANDDATA=1 PPC_ARGS=a3=1 PPC_RET=fn_802523B0=0x91404000,fn_802523C0=0x91405000 PPC_POKE=a1+0x160=0x91400000,0x9140000c=2,0x91400008=0x91401000,a1+0x16c=1,a1+0x80=0x91402000,0x91402078=0x91403000
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj80 { VS1(a) VS1(b) VS1(c) virtual void Go(); };
extern "C" {
extern const F32 lbl_8037DC74[];
extern const F32 lbl_8037DC78[];
extern const F32 lbl_8037DC7C[];
void fn_8026F9E0(F32* box);
void fn_8026FB34(F32* box, Vec3f* pts, int n);
void fn_8026FA30(F32* box, Vec3f* p);
F32* fn_802523B0(void* o, int i);
Vec3f* fn_802523C0(void* o, int i);
void fn_8000FBA0(F32*, F32*);  // out a1=16 in a2=16
}
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            volatile float m = X[r * 4 + 1] * Y[4 + c];
            float t = m;
            t = X[r * 4] * Y[c] + t;
            C[r * 4 + c] = X[r * 4 + 2] * Y[8 + c] + t;
        }
        C[r * 4 + 3] = zero;
    }
    for (int c = 0; c < 3; c++) {
        volatile float m = X[13] * Y[4 + c];
        float t = m;
        t = X[12] * Y[c] + t;
        t = X[14] * Y[8 + c] + t;
        C[12 + c] = t + Y[12 + c];
    }
    C[15] = one;
}
static inline Vec3f Xf(const F32* M, float vx, float vy, float vz)
{
    volatile float mx = vy * M[4];
    float x = mx;
    x = vx * M[0] + x;
    x = vz * M[8] + x;
    volatile float my = vy * M[5];
    float y = my;
    y = vx * M[1] + y;
    y = vz * M[9] + y;
    volatile float mz = vy * M[6];
    float z = mz;
    z = vx * M[2] + z;
    z = vz * M[10] + z;
    return Vec3f(x + M[12], y + M[13], z + M[14]);
}
extern "C" void fn_802083D0(char* o, int a, int flag)
{
    char* body = F(char*, o, 0x160);
    if (!body)
        return;
    if (F(int, o, 0x16c) == 0 && a == 0)
        return;
    float box[6];
    fn_8026F9E0(box);
    float zero = lbl_8037DC74[0];
    if (flag) {
        for (unsigned i = 0; i < F(unsigned, body, 0xc); ) {
            char* e = F(char*, body, 8) + i * 0x5c;
            float mnx = F(float, e, 0x8), mny = F(float, e, 0xc), mnz = F(float, e, 0x10);
            float mxx = F(float, e, 0x14), mxy = F(float, e, 0x18), mxz = F(float, e, 0x1c);
            Vec3f pts[8];
            pts[0] = Vec3f(mnx, mny, mnz);
            pts[1] = Vec3f(mnx, mny, mxz);
            pts[2] = Vec3f(mnx, mxy, mnz);
            pts[3] = Vec3f(mnx, mxy, mxz);
            pts[4] = Vec3f(mxx, mny, mnz);
            pts[5] = Vec3f(mxx, mny, mxz);
            pts[6] = Vec3f(mxx, mxy, mnz);
            pts[7] = Vec3f(mxx, mxy, mxz);
            const F32* X = F(const F32*, fn_802523B0(o, i), 0xd8);
            const F32* Y = fn_802523B0(o, i);
            float C[16];
            Mul4(C, X, Y, zero, lbl_8037DC78[0]);
            float D[16];
            fn_8000FBA0(D, C);
            for (int k = 0; k < 8; k++) {
                Vec3f* v = fn_802523C0(o, i);
                float px = pts[k].x + v->x;
                float py = pts[k].y + v->y;
                float pz = pts[k].z + v->z;
                pts[k] = Xf(D, px, py, pz);
            }
            fn_8026FB34(box, pts, 8);
            i++;
        }
    } else {
        for (unsigned i = 0; i < F(unsigned, body, 0xc); ) {
            float r = F(float, F(char*, body, 8) + i * 0x5c, 0x20);
            const F32* X = F(const F32*, fn_802523B0(o, i), 0xd8);
            const F32* Y = fn_802523B0(o, i);
            float C[16];
            Mul4(C, X, Y, zero, lbl_8037DC78[0]);
            float D[16];
            fn_8000FBA0(D, C);
            Vec3f* v = fn_802523C0(o, i);
            i++;
            Vec3f p = Xf(D, v->x, v->y, v->z);
            Vec3f lo(p.x - r, p.y - r, p.z - r);
            Vec3f hi(p.x + r, p.y + r, p.z + r);
            fn_8026FA30(box, &lo);
            fn_8026FA30(box, &hi);
        }
    }
    float k = lbl_8037DC7C[0];
    float ex = (box[3] - box[0]) * k;
    float ey = (box[4] - box[1]) * k;
    float ez = (box[5] - box[2]) * k;
    Vec3f c(box[0] + ex, box[1] + ey, box[2] + ez);
    F(Vec3f, o, 0x288) = c;
    F(Vec3f, o, 0x294) = c;
    box[0] = -ex; box[1] = -ey; box[2] = -ez;
    box[3] = ex; box[4] = ey; box[5] = ez;
    F(Vec3f, o, 0x13c) = Vec3f(box[0], box[1], box[2]);
    F(Vec3f, o, 0x148) = Vec3f(box[3], box[4], box[5]);
    float sx = F(float, o, 0x148) * F(float, o, 0x148);
    float sy = F(float, o, 0x14c) * F(float, o, 0x14c);
    float sz = F(float, o, 0x150) * F(float, o, 0x150);
    F(float, o, 0x154) = fn_8018CF54((sx + sy) + sz);
    if (F(int, o, 0x270) == 0) {
        const F32* m = (const F32*)(o + 0x40);
        float cx = F(float, o, 0x288);
        float cy = F(float, o, 0x28c);
        float cz = F(float, o, 0x290);
        volatile float tx = cy * m[3];
        float x = tx;
        x = cx * m[0] + x;
        x = cz * m[6] + x;
        volatile float ty = cy * m[4];
        float y = ty;
        y = cx * m[1] + y;
        y = cz * m[7] + y;
        volatile float tz = cy * m[5];
        float z = tz;
        z = cx * m[2] + z;
        z = cz * m[8] + z;
        Vec3f r(x + F(float, o, 0x34), y + F(float, o, 0x38), z + F(float, o, 0x3c));
        F(Vec3f, o, 0x27c) = r;
    }
    float mxv = box[5];
    if (!(box[4] <= box[5]))
        mxv = box[4];
    float big = mxv;
    if (!(box[3] <= mxv))
        big = box[3];
    char* ob = F(char*, o, 0x80);
    F(float, ob, 0x5c) = big;
    F(float, F(char*, o, 0x80), 0x5c) = F(float, F(char*, o, 0x80), 0x5c) + F(float, F(char*, o, 0x80), 0x5c);
    char* b4 = F(char*, o, 0x80);
    if (F(unsigned char, b4, 1) & 0x20) {
        Obj80* t = F(Obj80*, b4, 0x78);
        t->Go();
        return;
    }
    char* lod;
    if (!(F(unsigned short, b4, 2) & 4))
        lod = F(char*, b4, 0x78);
    else {
        char* p = F(char*, b4, 0x78);
        if (!(zero >= F(float, p, 8)))
            lod = F(char*, p, 0);
        else if (!(zero >= F(float, p, 0xc)))
            lod = F(char*, p, 4);
        else
            lod = F(char*, p, 8);
    }
    if (!lod)
        return;
    const F32* M4 = (const F32*)(b4 + 0x10);
    Vec3f q = Xf(M4, F(float, lod, 4), F(float, lod, 8), F(float, lod, 0xc));
    F(Vec3f, b4, 0x50) = q;
    float rr = F(float, b4, 0x5c);
    F(Vec3f, b4, 0x60) = Vec3f(F(float, b4, 0x50) - rr, F(float, b4, 0x54) - rr, F(float, b4, 0x58) - rr);
    float rr2 = F(float, b4, 0x5c);
    F(Vec3f, b4, 0x6c) = Vec3f(F(float, b4, 0x50) + rr2, F(float, b4, 0x54) + rr2, F(float, b4, 0x58) + rr2);
}
