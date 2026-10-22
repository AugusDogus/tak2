#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern int lbl_80407024, lbl_80407028;
extern const F32 lbl_8037F810[];
extern const F32 lbl_8037F814[];
extern const F32 lbl_8037F818[];
void fn_8022A118(void*, void*, void*, void*, int);
void fn_8020EA44(void*, void*);  // out a2=9
void fn_8022AE00(void*);
int fn_801C877C(int, void*, void*, void*, void*);
}
extern "C" void fn_8022B108(char* o, Vec3f* out1, Vec3f* out2)
{
    if (!(F(unsigned, o, 0x20) & 0x40)) {
        char* n = o + 0x3b8;
        char* nv = o + 0x3d4;
        if (!(F(unsigned, o, 0x20) & 0x10)) {
            char* m = o + 0x74;
            F(int, o, 0xb4) = 0;
            if (!(F(unsigned, o, 0x20) & lbl_80407024)) {
                const F32* A = F(const F32*, F(char*, o, 0x18), 0x20);
                const F32* B = F(const F32*, F(char*, o, 0x1c), 0x20);
                float C[9];
                for (int r = 0; r < 3; r++)
                    for (int c = 0; c < 3; c++) {
                        float t = A[r * 3 + 1] * B[c * 3 + 1];
                        t = A[r * 3] * B[c * 3] + t;
                        C[r * 3 + c] = A[r * 3 + 2] * B[c * 3 + 2] + t;
                    }
                float D[9];
                for (int i = 0; i < 9; i++)
                    D[i] = C[i];
                float zero = lbl_8037F810[0];
                F32* mf = (F32*)m;
                mf[0] = D[0]; mf[1] = D[1]; mf[2] = D[2];
                mf[4] = D[3]; mf[5] = D[4]; mf[6] = D[5];
                mf[8] = D[6]; mf[9] = D[7]; mf[10] = D[8];
                mf[14] = zero; mf[3] = zero; mf[7] = zero; mf[11] = zero; mf[12] = zero; mf[13] = zero;
                mf[15] = lbl_8037F814[0];
                F(unsigned, o, 0x20) = F(unsigned, o, 0x20) | lbl_80407024;
            }
            float buf[9];
            fn_8022A118(o, m, F(char*, o, 0x18) + 0x10, F(char*, o, 0x1c), 8);
            fn_8020EA44(m, buf);
            fn_8022A118(o, buf, F(char*, o, 0x1c) + 0x10, F(char*, o, 0x18), 0);
            F(unsigned, o, 0x20) = F(unsigned, o, 0x20) | lbl_80407028;
        }
        if (!(F(unsigned, o, 0x20) & 0x20))
            fn_8022AE00(o);
        int cnt = F(int, o, 0xb4);
        if (cnt > 0) {
            F(int, o, 0x3c4) = fn_801C877C(cnt, o + 0x178, n, o + 0x3c8, nv);
        } else {
            F(Vec3f, o, 0x3d4) = F(Vec3f, o, 0x3b8);
            Vec3f v = F(Vec3f, o, 0x3d4);
            float len = v.Length();
            int ok;
            if (IsZero(len, lbl_8037F814[0]))
                ok = 0;
            else {
                float inv = lbl_8037F814[0] / len;
                Vec3f nn(F(float, o, 0x3d4) * inv, F(float, o, 0x3d8) * inv, F(float, o, 0x3dc) * inv);
                F(Vec3f, o, 0x3d4) = nn;
                ok = 1;
            }
            if (!ok) {
                F(float, o, 0x3d4) = lbl_8037F810[0];
                F(float, o, 0x3dc) = lbl_8037F810[0];
                F(float, o, 0x3d8) = lbl_8037F814[0];
            }
            char* A = F(char*, o, 0x18);
            char* B = F(char*, o, 0x1c);
            float ma = F(float, A, 0x1c);
            float sum = ma + F(float, B, 0x1c);
            float t;
            if (!IsZero(sum, ma))
                t = F(float, F(char*, o, 0x18), 0x1c) / sum;
            else
                t = lbl_8037F818[0];
            Vec3f d(F(float, o, 0x3b8) * t, F(float, o, 0x3bc) * t, F(float, o, 0x3c0) * t);
            Vec3f P = *F(Vec3f*, F(char*, o, 0x18), 0x24);
            Vec3f r(P.x + d.x, P.y + d.y, P.z + d.z);
            F(Vec3f, o, 0x3c8) = r;
            F(int, o, 0x3c4) = 0;
        }
        F(unsigned, o, 0x20) = F(unsigned, o, 0x20) | 0x40;
    }
    *out1 = F(Vec3f, o, 0x3c8);
    *out2 = F(Vec3f, o, 0x3d4);
}
