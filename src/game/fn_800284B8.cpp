#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/alloc.h"
extern "C" {
extern const F32 lbl_803472F0[], lbl_803472F4[];   // 1.0, 0.0
char* fn_801D5FBC(void*, void*, int);          // script object argument
char* fn_802AB73C(void*, void*, S32*);         // script string argument (own flag out) out a3=1 in a3=0
float fn_802AB6B8(void*, void*);               // script float argument
char* fn_8023B9F8(char*, char*);               // node of an object by name
void fn_8020EB48(char*, Vec3f*);               // matrix -> Euler angles; out a2=3
float fn_8018D424(float);                      // sinf
float fn_8018D25C(float);                      // cosf
void fn_802AD2A8(char*);                       // node transform changed
}

struct Mtx44 {
    F32 m[4][4];
    void Set(const Mtx44& o) {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2]; m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2]; m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0]; m[2][1] = o.m[2][1]; m[2][2] = o.m[2][2]; m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0]; m[3][1] = o.m[3][1]; m[3][2] = o.m[3][2]; m[3][3] = o.m[3][3];
    }
};
extern "C" {
void fn_8000FBA0(Mtx44* dst, const Mtx44* src);   // matrix copy; out a1=16
}

// t = a * Rot(angle) for the elementary rotations (zero terms folded; column 3 is (0,0,0,1)).
#define ROW(i, body) { float x = a.m[i][0], y = a.m[i][1], zz = a.m[i][2]; body; t.m[i][3] = lbl_803472F4[0]; }
static inline void MulX(Mtx44& t, const Mtx44& a, float s, float c) {
#define BODY(i) t.m[i][0] = x; t.m[i][1] = y * c + zz * -s; t.m[i][2] = y * s + zz * c
    ROW(0, BODY(0)) ROW(1, BODY(1)) ROW(2, BODY(2)) ROW(3, BODY(3)) t.m[3][3] = lbl_803472F0[0];
#undef BODY
}
static inline void MulY(Mtx44& t, const Mtx44& a, float s, float c) {
#define BODY(i) t.m[i][0] = x * c + zz * s; t.m[i][1] = y; t.m[i][2] = x * -s + zz * c
    ROW(0, BODY(0)) ROW(1, BODY(1)) ROW(2, BODY(2)) ROW(3, BODY(3)) t.m[3][3] = lbl_803472F0[0];
#undef BODY
}
static inline void MulZ(Mtx44& t, const Mtx44& a, float s, float c) {
#define BODY(i) t.m[i][0] = x * c + y * -s; t.m[i][1] = x * s + y * c; t.m[i][2] = zz
    ROW(0, BODY(0)) ROW(1, BODY(1)) ROW(2, BODY(2)) ROW(3, BODY(3)) t.m[3][3] = lbl_803472F0[0];
#undef BODY
}

// M = M * Rot(angle) the long way: through the product, a copied temporary and a field copy.
#define ROTATE(mul, ang) { \
    float a_ = ang; \
    float s = fn_8018D424(a_), c = fn_8018D25C(a_); \
    PORT_TEMP0(Mtx44, T); \
    mul(T, M, s, c); \
    fn_8000FBA0(&tmp, &T); \
    t3 = tmp; \
    M.Set(t3); \
}

// Script: rotate a node by `ang` about Z around its rest pose: M = T(-t) R^-1 Rz(ang) R T(t),
// where t and R are the rest translation and orientation (the matrix at node+0xd8).
extern "C" void fn_800284B8(void* a, void* b) {
    char* obj = fn_801D5FBC(a, b, 0);
    PORT_TEMP0(S32, own);
    char* name = fn_802AB73C(a, b, &own);
    float ang = fn_802AB6B8(a, b);
    char* node = fn_8023B9F8(obj, name);
    char* rest = F(GP(char), node, 0xd8);
    Mtx44& M = F(Mtx44, node, 0x40);
    Vec3f t = Vec3f(F(F32, rest, 0x30), F(F32, rest, 0x34), F(F32, rest, 0x38));
    Vec3f nt = Vec3f(-t.x, -t.y, -t.z);
    float one = lbl_803472F0[0], z = lbl_803472F4[0];
    M.m[0][0] = one; M.m[0][1] = z; M.m[0][2] = z; M.m[0][3] = z;
    M.m[1][0] = z; M.m[1][1] = one; M.m[1][2] = z; M.m[1][3] = z;
    M.m[2][0] = z; M.m[2][1] = z; M.m[2][2] = one; M.m[2][3] = z;
    M.m[3][0] = nt.x; M.m[3][1] = nt.y; M.m[3][2] = nt.z; M.m[3][3] = one;
    PORT_TEMP0(Vec3f, E);
    fn_8020EB48(rest, &E);
    PORT_TEMP0(Mtx44, tmp);
    Mtx44 t3;
    ROTATE(MulY, -E.y)
    ROTATE(MulX, -E.x)
    ROTATE(MulZ, -E.z)
    ROTATE(MulZ, ang)
    ROTATE(MulZ, E.z)
    ROTATE(MulX, E.x)
    ROTATE(MulY, E.y)
    {
        PORT_TEMP0(Mtx44, T);
        T.Set(M);
        T.m[3][0] = T.m[3][0] + t.x;
        T.m[3][1] = T.m[3][1] + t.y;
        T.m[3][2] = T.m[3][2] + t.z;
        fn_8000FBA0(&tmp, &T);
        t3 = tmp;
        M.Set(t3);
    }
    fn_802AD2A8(node);
    if (own && name) operator delete[](name);
}
