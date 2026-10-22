#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_803E744C[];             // 4x4 basis/flip matrix
void fn_802C137C(F32* out, const F32* m);                       // 4x4 inverse out a1=16 in a2=16
void fn_802ECE70(char* o, F32* mv, F32* a, F32* b, S32* k, F32* c, char* elem);  // in a2=16,a3=3,a4=3,a5=1,a6=3
int fn_802ED5A4(char* o, F32* mv, F32* a, F32* b, F32* c, char* node);  // in a2=16,a3=3,a4=3,a5=3
void fn_8029F92C(char*);
}

struct M4 { F32 m[16]; };
typedef Vec3f V3;
static inline Vec3f Rot(Vec3f v, const F32* m) {
    return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2], v.x * m[4] + v.y * m[5] + v.z * m[6], v.x * m[8] + v.y * m[9] + v.z * m[10]);
}
static inline Vec3f Neg(Vec3f v) { return Vec3f(-v.x, -v.y, -v.z); }

static inline void MulRow(F32* o, const F32* a, const F32* b) {
    float x0 = a[0] * b[0] + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
    float x1 = a[0] * b[1] + a[1] * b[5] + a[2] * b[9] + a[3] * b[13];
    float x2 = a[0] * b[2] + a[1] * b[6] + a[2] * b[10] + a[3] * b[14];
    float x3 = a[0] * b[3] + a[1] * b[7] + a[2] * b[11] + a[3] * b[15];
    o[0] = x0; o[1] = x1; o[2] = x2; o[3] = x3;
}
#define MUL4(o, a, b) do { MulRow((o), (a), (b)); MulRow((o) + 4, (a) + 4, (b)); MulRow((o) + 8, (a) + 8, (b)); MulRow((o) + 12, (a) + 12, (b)); } while (0)

// Render-prepare pass for a scene object: view matrix = inverse(M * lbl_803E744C), eye vectors from
// M, then its (up to 10) element slots and the node list are processed with that view.
extern "C" void fn_802EC968(char* o, F32* M) {
    if (F(int, o, 0xc) == 0) return;
    if (F(int, o, 0x18) == 0 && F(int, o, 0x44) == 0) return;
    M4 Inv;
    M4 T;
    MUL4(T.m, M, lbl_803E744C);
    fn_802C137C(Inv.m, T.m);
    M4 Mv = Inv;
    Vec3f p(M[12], M[13], M[14]);
    Vec3f d = Rot(p, M);
    Vec3f A = Neg(d);
    Vec3f B = Neg(Vec3f(M[2], M[6], M[10]));
    Vec3f C = A;
    int k = 0;
    if (F(unsigned, o, 0x18) != 0) {
        for (unsigned i = 0; i < F(unsigned, o, 0x18); ) {
            fn_802ECE70(o, Mv.m, &A.x, &B.x, &k, &C.x, F(char*, o, 0x14) + i * 0x24);
            i++;
            if (i >= F(unsigned, o, 0x18)) break;
            if (k > 9) break;
        }
        if (k <= 9) {
            for (int j = k; j <= 9; j++) fn_8029F92C(F(char*, o, 0x1c + j * 4));
        }
    }
    for (char* n = F(char*, o, 0x44); n; n = F(char*, n, 0x44)) {
        if (fn_802ED5A4(o, Mv.m, &A.x, &B.x, &C.x, n) == 0) fn_8029F92C(F(char*, n, 0x3c));
    }
}
