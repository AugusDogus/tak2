#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80384060[];
extern const F32 lbl_80384074[];
extern const F32 lbl_80384078[];
extern const F32 lbl_8038407C[];
extern S32 lbl_80384070;
extern const F32 lbl_80406F68[];
extern const F32 lbl_80406F6C[];
extern char lbl_8040605C[];
extern char lbl_803D7078[];
void fn_802A4D0C(int, int);
void fn_802A4C90(int);
float fn_802A5174(int, float);
float fn_801CDF9C(void*, float);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
}
extern "C" int fn_802A1F68(char* o, float dt)
{
    float zero = lbl_80384060[0];
    F(float, o, 0x30) = F(float, o, 0x30) - dt;
    if (!(F(float, o, 0x30) > zero)) {
        int n = F(int, o, 0x70);
        float f25 = lbl_80406F6C[0] / (float)n;
        float ang = F(float, o, 0x98);
        for (int i = 0; i < n; i++) {
            int idx = F(int, o, 0x34);
            int h = F(int, F(char*, o, 0x3c), idx * 4);
            fn_802A4D0C(h, 1);
            fn_802A4C90(F(int, F(char*, o, 0x3c), F(int, o, 0x34) * 4));
            if (F(float, o, 0x68) == zero) {
                F(float, F(char*, o, 0x7c), F(int, o, 0x34) * 4) = zero;
                F(float, F(char*, o, 0x80), F(int, o, 0x34) * 4) = ang;
                F(float, F(char*, o, 0x84), F(int, o, 0x34) * 4) = fn_802A5174(F(int, o, 0x4c), F(float, o, 0x48));
                F(float, F(char*, o, 0x88), F(int, o, 0x34) * 4) = fn_802A5174(F(int, o, 0x58), F(float, o, 0x54));
                F(float, F(char*, o, 0x94), F(int, o, 0x34) * 4) = zero;
            } else {
                F(float, F(char*, o, 0x7c), F(int, o, 0x34) * 4) = fn_801CDF9C(lbl_8040605C, F(float, o, 0x50));
                F(float, F(char*, o, 0x80), F(int, o, 0x34) * 4) = fn_801CDF9C(lbl_8040605C, lbl_80406F6C[0]);
                F(float, F(char*, o, 0x84), F(int, o, 0x34) * 4) = fn_802A5174(F(int, o, 0x4c), F(float, o, 0x48));
                F(float, F(char*, o, 0x88), F(int, o, 0x34) * 4) = fn_802A5174(F(int, o, 0x58), F(float, o, 0x54));
                F(float, F(char*, o, 0x94), F(int, o, 0x34) * 4) = fn_802A5174(F(int, o, 0x6c), F(float, o, 0x68));
            }
            int cur = F(int, o, 0x34);
            float k0 = lbl_80384060[0];
            if (!(F(float, F(char*, o, 0x88), cur * 4) > k0))
                F(int, F(char*, o, 0x88), cur * 4) = lbl_80384070;
            float v = fn_802A5174(F(int, o, 0x64), F(float, o, 0x60));
            float f29 = v * lbl_80384074[0];
            float a1 = F(float, F(char*, o, 0x84), F(int, o, 0x34) * 4) * F(float, o, 0x5c);
            float f1 = -a1;
            float f2 = F(float, F(char*, o, 0x88), F(int, o, 0x34) * 4);
            float f30;
            if (f2 == k0) {
                if (f1 == k0)
                    f30 = k0;
                else if (f1 > k0)
                    f30 = lbl_80406F68[0] * lbl_80384074[0];
                else
                    f30 = -lbl_80406F68[0] * lbl_80384074[0];
            } else
                f30 = fn_8018C24C(f1, f2);
            float sn = fn_8018D424(f30);
            float cs = fn_8018D25C(f30);
            F(float, F(char*, o, 0x8c), F(int, o, 0x34) * 4) = f29 * cs;
            F(float, F(char*, o, 0x90), F(int, o, 0x34) * 4) = f29 * sn;
            int nx = F(int, o, 0x34) + 1;
            F(int, o, 0x34) = nx;
            if (nx == F(int, o, 0x38))
                F(int, o, 0x34) = 0;
            ang = ang + f25;
        }
        F(float, o, 0x30) = F(float, o, 0x30) + F(float, o, 0x74);
        float a = F(float, o, 0x98) + F(float, o, 0x78);
        if (a > lbl_80384078[0] || !(a >= lbl_8038407C[0]))
            a = lbl_80384060[0];
        float pi = lbl_80406F68[0];
        if (a < -pi) {
            do {
                a += lbl_80406F6C[0];
            } while (a < -pi);
        }
        if (a > pi) {
            do {
                a -= lbl_80406F6C[0];
            } while (a > pi);
        }
        F(float, o, 0x98) = a;
    }
    for (int k = 0; k < F(int, o, 0x38); k++) {
        int h = F(int, F(char*, o, 0x3c), k * 4);
        char* ent = F(char*, lbl_803D7078, 0x18) + (unsigned short)(h >> 16) * 0x8c;
        if (F(unsigned short, ent, 8) & 4) {
            F32* p7c = (F32*)(F(char*, o, 0x7c) + k * 4);
            F32* p88 = (F32*)(F(char*, o, 0x88) + k * 4);
            *p7c = *p88 * dt + *p7c;
            F32* p80 = (F32*)(F(char*, o, 0x80) + k * 4);
            *p80 = F(float, o, 0x5c) * dt + *p80;
            float ang2 = *(F32*)(F(char*, o, 0x80) + k * 4);
            float sn = fn_8018D424(ang2);
            float cs = fn_8018D25C(ang2);
            Vec3f base = *F(Vec3f*, o, 0x18);
            float r84 = F(float, F(char*, o, 0x84), k * 4);
            float r7c = F(float, F(char*, o, 0x7c), k * 4);
            float bx = r84 * sn + base.x;
            float bz = r84 * cs + base.z;
            Vec3f nb(bx, base.y + r7c, bz);
            float r8c = F(float, F(char*, o, 0x8c), k * 4);
            float r90 = F(float, F(char*, o, 0x90), k * 4);
            Vec3f e(r8c * cs, r90, r8c * -sn);
            Vec3f p1(nb.x + e.x, nb.y + e.y, nb.z + e.z);
            F(Vec3f, F(char*, o, 0x40), k * 12) = p1;
            Vec3f p2(nb.x - e.x, nb.y - e.y, nb.z - e.z);
            F(Vec3f, F(char*, o, 0x44), k * 12) = p2;
            if (!(F(float, F(char*, o, 0x7c), k * 4) < F(float, o, 0x50)))
                fn_802A4D0C(F(int, F(char*, o, 0x3c), k * 4), 0);
            float q = F(float, F(char*, o, 0x94), k * 4);
            if (q != lbl_80384060[0]) {
                q = q - dt;
                F(float, F(char*, o, 0x94), k * 4) = q;
                if (!(F(float, F(char*, o, 0x94), k * 4) > lbl_80384060[0]))
                    fn_802A4D0C(F(int, F(char*, o, 0x3c), k * 4), 0);
            }
        }
    }
    return 1;
}
