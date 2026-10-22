#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AE24C=1 PPC_FEWVALS=2
// ppcdiff-plain: off random u16 loop count (up to 65535 iterations) hits the step limit at different points in the two versions; steered run below covers two iterations
// ppcdiff-run: PPC_POKE=a1+4=0x91300000,0x91300028=0x00020000,0x91300004=0x91330000,a1+0xc=0x91310000,0x91310000=0x91320000,0x91310024=0x91320000,0x91320000=0x91321000,0x91320004=1,0x91321000=0x91322000,0x91322000=0,0x9132202c=0x91323000,0x91322024=8,a1+8=0x91340000,a1+0x44=0x91350000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_803833C4[];
F32* fn_802AE24C(void*);
void fn_8027B60C(void*, void*, int);
}
// Row-vector point transform by a 4x4 matrix; term order of the original (middle term first).
static inline Vec3f Xf(const F32* M, const Vec3f& v)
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
extern "C" void fn_8027A224(char* o, float dt)
{
    float f29 = 0, f30 = 0;
    float K = lbl_803833C4[0];
    int active = !IsZero(dt, K);
    if (active) {
        char* P = F(char*, o, 0x44);
        float d = dt + F(float, P, 0x2c);
        f29 = F(float, P, 0x28) / dt;
        f30 = lbl_803833C4[0] / d;
    }
    char* M = F(char*, o, 4);
    for (unsigned i = 0; i < F(unsigned short, M, 0x28); i++) {
        char* rec = F(char*, o, 0xc) + i * 0x24;
        char* p0 = F(char*, rec, 0);
        char* A = F(char*, p0, 0);
        int idx = F(int, p0, 4);
        char* B = F(char*, A, 0);
        char* base = F(char*, B, 0x2c);
        int off = idx * F(int, B, 0x24);
        F32* dest = (F32*)(base + off);
        char* vert = F(char*, M, 4) + i * 0x1c;
        Vec3f tmp;
        int doStore = 0;
        if (F(int, rec, 0x20)) {
            F32* m = fn_802AE24C(F(void*, rec, 0x20));
            Vec3f pv(F(float, vert, 0), F(float, vert, 4), F(float, vert, 8));
            Vec3f w = Xf(m, pv);
            const F32* N = (const F32*)(F(char*, o, 8) + 0x10);
            tmp = Xf(N, w);
            doStore = 1;
        } else if (F(unsigned char, vert, 0x19) & 2) {
            const F32* N = (const F32*)(F(char*, o, 8) + 0x10);
            Vec3f pv(F(float, vert, 0), F(float, vert, 4), F(float, vert, 8));
            tmp = Xf(N, pv);
            doStore = 1;
        } else if (active) {
            char* P = F(char*, o, 0x44);
            float s = F(float, P, 0x2c);
            Vec3f cur(dest[0] * s, dest[1] * s, dest[2] * s);
            const F32* N = (const F32*)(F(char*, o, 8) + 0x10);
            Vec3f pv(F(float, vert, 0), F(float, vert, 4), F(float, vert, 8));
            Vec3f w = Xf(N, pv);
            Vec3f v1(w.x * dt, w.y * dt, w.z * dt);
            Vec3f nx(cur.x + v1.x, cur.y + v1.y, cur.z + v1.z);
            Vec3f t2(nx.x * f30, nx.y * f30, nx.z * f30);
            F(Vec3f, rec, 4) = t2;
            Vec3f r = F(Vec3f, F(char*, o, 0xc) + i * 0x24, 4);
            Vec3f dd(r.x - dest[0], r.y - dest[1], r.z - dest[2]);
            Vec3f sc(dd.x * f29, dd.y * f29, dd.z * f29);
            F(Vec3f, F(char*, o, 0xc) + i * 0x24, 0x10) = sc;
            Vec3f np = F(Vec3f, F(char*, o, 0xc) + i * 0x24, 4);
            dest[0] = np.x;
            dest[1] = np.y;
            dest[2] = np.z;
        }
        if (doStore) {
            dest[0] = tmp.x;
            dest[1] = tmp.y;
            dest[2] = tmp.z;
        }
        fn_8027B60C(o, dest, i != 0);
        M = F(char*, o, 4);
    }
}
