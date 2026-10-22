// ppcdiff-plain: off the segment count is random and loops to the step limit; every run pins it
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_AFTER=fn_801C9980:a2+0=0x3f800000;fn_801C9980:a2+4=0x40000000;fn_801C9980:a2+8=0x3f800000 PPC_POKE=a1+0x440=2,a1+0x590=3,a1+0x448=0x3f800000,a1+0x44c=0x3f800000,a1+0x450=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_AFTER=fn_801C9980:a2+0=0x3f800000;fn_801C9980:a2+4=0x40000000;fn_801C9980:a2+8=0x3f800000 PPC_POKE=a1+0x440=2,a1+0x590=3,a1+0x448=0x3f800000,a1+0x44c=0x40400000,a1+0x450=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_AFTER=fn_801C9980:a2+0=0x3f800000;fn_801C9980:a2+4=0x40000000;fn_801C9980:a2+8=0x3f800000 PPC_POKE=a1+0x440=2,a1+0x590=3,a1+0x448=0x3f800000,a1+0x44c=0x40000000,a1+0x450=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x440=2,a1+0x590=3
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x440=2,a1+0x590=3
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x440=2,a1+0x590=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x440=1,a1+0x590=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x440=3,a1+0x590=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_POKE=a1+0x440=0,a1+0x590=5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_8035A58C[], lbl_8035A590[], lbl_8035A594[], lbl_8035A598[];
extern float lbl_80406F68;
extern float lbl_803C6E88[];
void fn_800A4158(char*, char*, int, int);
void fn_801C9980(char*, float*, int, float);   // out a2=3
float fn_8018CF54(float);                      // sqrt
float fn_8018C24C(float, float);               // atan2
float fn_8018D424(float);                      // sin
float fn_8018D25C(float);                      // cos
void fn_8000FBA0(void* dst, void* src);   // out a1=16 in a2=16f
char* fn_8023B9D0(char*, int);
void fn_802AEC24(char*, float*);               // in a2=16f
void fn_8023F858(char*);
void fn_800A3A40(char*);
}

struct F3 { F32 a[3]; };
struct F16 { F32 a[16]; };
static inline float Atan2(float y, float x) {
    float z = lbl_8035A590[0];
    if (x == z) {
        if (y == z) return z;
        if (OLe(y, z)) return -lbl_80406F68 * lbl_8035A58C[0];
        return lbl_80406F68 * lbl_8035A58C[0];
    }
    return fn_8018C24C(y, x);
}
// Move a local point by an offset and place it with the 4x4 at m (rows of 4 floats), translation last.
static inline void Place(F32* o, const F32* c, const F32* off, const F32* m) {   // off, m: guest data
    float x = c[0] + off[0], z = c[2] + off[2], y = c[1] + off[1];
    float t = x * m[0]; t = y * m[4] + t; t = z * m[8] + t; float ox = t + m[12];
    t = x * m[1]; t = y * m[5] + t; t = z * m[9] + t; float oy = t + m[13];
    t = x * m[2]; t = y * m[6] + t; t = z * m[10] + t; float oz = t + m[14];
    o[0] = ox; o[1] = oy; o[2] = oz;
}

// Lay a two-rail strip (paths at +0x448 and +0x4d8, w[0x440] segments) over the world: for each segment take the midpoints of the rails,
// build a yaw/pitch rotation from the rail direction and the height difference of the rails, combine it with the segment's stored 4x4
// (w[0x57c] + i*64 + 0x14), hand the matrix to its body object and move the attached objects (w[0x588], w[0x58c]) to the segment
// ends. A final pass places the objects at the last segment's ends.
extern "C" void fn_800A3208(char* w) {
    fn_800A4158(w, w + 0x448, 0, F(int, w, 0x440));
    fn_800A4158(w, w + 0x4d8, 1, F(int, w, 0x440));
    F32 cur[6];
    F32* c0 = cur; F32* c1 = cur + 3;
    c0[0] = F(float, w, 0x448); c0[1] = F(float, w, 0x44c); c0[2] = F(float, w, 0x450);
    c1[0] = F(float, w, 0x4d8); c1[1] = F(float, w, 0x4dc); c1[2] = F(float, w, 0x4e0);
    GP(char)* objs = (GP(char)*)(w + 0x588);
    int n = F(int, w, 0x440);
    for (int i = 0; i < n;) {
        int i1 = i + 1;
        PORT_TEMP0(F3, aw);
        PORT_TEMP0(F3, bw);
        F32* A = aw.a;
        F32* B = bw.a;
        fn_801C9980(w + 0x448, A, 0, lbl_803C6E88[i1]);
        fn_801C9980(w + 0x4d8, B, 0, lbl_803C6E88[20 + i1]);
        if (F(unsigned char, F(char*, w, 0x57c), 4 + i) != 0xff) {
            float k = lbl_8035A58C[0];
            float s0 = A[0] + c0[0], s1 = A[1] + c0[1], s2 = A[2] + c0[2];
            float mx = s0 * k, my = s1 * k, mz = s2 * k;
            char* rec = F(char*, w, 0x57c) + i * 12;
            float my2 = my - F(float, rec, 0x3d8);
            float mz2 = mz - F(float, rec, 0x3dc);
            float ys = B[1] + c1[1];
            float dy = ys * k - my;
            float dx = A[0] - c0[0], dz = A[2] - c0[2], dyy = A[1] - c0[1];
            float h = fn_8018CF54(dx * dx + dz * dz);
            float pitch = Atan2(-dyy, h);
            float roll = fn_8018C24C(dy, lbl_8035A594[0]);
            float sp = fn_8018D424(pitch), cp = fn_8018D25C(pitch);
            float zero = lbl_8035A590[0], one = lbl_8035A598[0];
            PORT_TEMP0(F16, m1w);
            F32* M1 = m1w.a;
            M1[0] = cp; M1[1] = sp; M1[2] = zero; M1[3] = zero; M1[4] = -sp; M1[5] = cp; M1[6] = zero; M1[7] = zero;
            M1[8] = zero; M1[9] = zero; M1[10] = one; M1[11] = zero; M1[12] = zero; M1[13] = zero; M1[14] = zero; M1[15] = one;
            float sr = fn_8018D424(roll), cr = fn_8018D25C(roll);
            float ns = -sr;
            PORT_TEMP0(F16, m2w);
            F32* M2 = m2w.a;
            M2[0] = cr; M2[1] = zero; M2[2] = ns; M2[3] = zero; M2[4] = zero; M2[5] = one; M2[6] = zero; M2[7] = zero;
            M2[8] = sr; M2[9] = zero; M2[10] = cr; M2[11] = zero; M2[12] = zero; M2[13] = zero; M2[14] = zero; M2[15] = one;
            PORT_TEMP0(F16, pw);
            F32* P = pw.a;
            for (int r = 0; r < 4; r++) {
                float a0 = M1[r * 4], a1 = M1[r * 4 + 1], a2 = M1[r * 4 + 2];
                float t = a2 * sr; t = a0 * cr + t; P[r * 4] = t;
                P[r * 4 + 1] = a1;
                t = a2 * cr; t = a0 * ns + t; P[r * 4 + 2] = t;
                P[r * 4 + 3] = r == 3 ? one : zero;
            }
            fn_8000FBA0(M1, P);
            M1[12] = my2; M1[13] = mz2; M1[14] = mx;
            const F32* N = (const F32*)(F(char*, w, 0x57c) + i * 64 + 0x14);
            for (int r = 0; r < 4; r++) {
                float a0 = M1[r * 4], a1 = M1[r * 4 + 1], a2 = M1[r * 4 + 2];
                for (int c = 0; c < 3; c++) {
                    float t = a1 * N[4 + c]; t = a0 * N[c] + t; t = a2 * N[8 + c] + t;
                    P[r * 4 + c] = r == 3 ? t + N[12 + c] : t;
                }
                P[r * 4 + 3] = r == 3 ? one : zero;
            }
            fn_8000FBA0(M2, P);
            char* body = fn_8023B9D0(w, F(unsigned char, F(char*, w, 0x57c), 4 + i));
            fn_802AEC24(body, M2);
            if (i < F(int, w, 0x590)) {
                for (int j = 0; j <= 1; j++) {
                    char* o = objs[j];
                    if (o != 0) {
                        char* e = F(char*, w, 0x57c) + j * 0xc0 + i * 12 + 0x488;
                        F32 t[3];
                        Place(t, cur + j * 3, (const F32*)e, (const F32*)(F(char*, w, 0x80) + 0x10));
                        char* d = F(char*, o, 0xc) + i * 0x34 + 0x28;
                        F(float, d, 0) = t[0]; F(float, d, 4) = t[1]; F(float, d, 8) = t[2];
                    }
                }
            }
        }
        c0[0] = A[0]; c0[1] = A[1]; c0[2] = A[2];
        c1[0] = B[0]; c1[1] = B[1]; c1[2] = B[2];
        i = i1;
        n = F(int, w, 0x440);
    }
    for (int j = 0; j <= 1; j++) {
        char* o = objs[j];
        if (o != 0) {
            int m = F(int, w, 0x440);
            if (F(int, w, 0x590) > m) {
                char* e = F(char*, w, 0x57c) + j * 0xc0 + m * 12 + 0x488;
                F32 t[3];
                Place(t, cur + j * 3, (const F32*)e, (const F32*)(F(char*, w, 0x80) + 0x10));
                char* d = F(char*, o, 0xc) + m * 0x34 + 0x28;
                F(float, d, 0) = t[0]; F(float, d, 4) = t[1]; F(float, d, 8) = t[2];
            }
            fn_8023F858(o);
        }
    }
    fn_800A3A40(w);
}
