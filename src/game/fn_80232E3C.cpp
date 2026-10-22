#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037F8BC[];
}
extern "C" int fn_80232E3C(char* o)
{
    if (F(unsigned, o, 0x20) & 2)
        return F(int, o, 0x28);
    F(unsigned, o, 0x20) |= 2;
    char* B = F(char*, o, 0x1c);
    char* C = F(char*, o, 0x18);
    Vec3f p(F(float, C, 4), F(float, C, 8), F(float, C, 0xc));
    Vec3f Q = *F(Vec3f*, B, 0x24);
    Vec3f d(p.x - Q.x, p.y - Q.y, p.z - Q.z);
    const F32* m = F(const F32*, B, 0x20);
    // rounded like the original: d.x * m[k] rounded, then the y and z products fused in turn
    Vec3f L(d.z * m[2] + (d.y * m[1] + d.x * m[0]), d.z * m[5] + (d.y * m[4] + d.x * m[3]), d.z * m[8] + (d.y * m[7] + d.x * m[6]));
    F(int, o, 0x2c) = 0;
    Vec3f A(__builtin_fabs(L.x), __builtin_fabs(L.y), __builtin_fabs(L.z));
    Vec3f E = F(Vec3f, B, 0x10);
    Vec3f* cp = &F(Vec3f, o, 0x30);
    // `>` tests with the outside side first: NaN goes to the outside side, as in the original (cror eq,lt; bso)
    if (A.x > E.x) {
        if (A.y > E.y) {
            if (A.z > E.z) { cp->x = E.x; cp->y = E.y; cp->z = E.z; }
            else { cp->x = E.x; cp->y = E.y; cp->z = A.z; }
        } else {
            if (A.z > E.z) { cp->x = E.x; cp->y = A.y; cp->z = E.z; }
            else { cp->x = E.x; cp->y = A.y; cp->z = A.z; }
        }
    } else {
        if (A.y > E.y) {
            if (A.z > E.z) { cp->x = A.x; cp->y = E.y; cp->z = E.z; }
            else { cp->x = A.x; cp->y = E.y; cp->z = A.z; }
        } else {
            if (A.z > E.z) { cp->x = A.x; cp->y = A.y; cp->z = E.z; }
            else {
                *cp = A;
                F(int, o, 0x2c) = 1;
            }
        }
    }
    Vec3f d2(A.x - cp->x, A.y - cp->y, A.z - cp->z);
    Vec3f sq(d2.x * d2.x, d2.y * d2.y, d2.z * d2.z);
    float dist2 = sq.x + sq.y + sq.z;
    float rad = F(float, F(char*, o, 0x18), 0x10);
    int hit = !(dist2 > rad * rad);
    F(int, o, 0x28) = hit;
    if (hit) {
        float K = lbl_8037F8BC[0];
        if (L.x < K) cp->x = -cp->x;
        if (L.y < K) cp->y = -cp->y;
        if (L.z < K) cp->z = -cp->z;
        char* B2 = F(char*, o, 0x1c);
        Vec3f r = *cp * *F(Mtx33*, B2, 0x20);
        Vec3f Q2 = *F(Vec3f*, B2, 0x24);
        Vec3f s(r.x + Q2.x, r.y + Q2.y, r.z + Q2.z);
        *cp = s;
    }
    return F(int, o, 0x28);
}
