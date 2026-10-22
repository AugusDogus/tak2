#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_802EEBBC(void*);
void fn_802EF1C8(void*, void*, Vec3f*, Vec3f*, int);  // in a3=6 a4=6
int fn_802EFD9C(void*, void*);
void fn_802F0054(void*, void*);
void fn_802EFE70(void*, void*);
}
static inline void Frame(const F32* A, Vec3f* v, Vec3f* u)
{
    Vec3f t(A[12], A[13], A[14]);
    Vec3f t2 = t;
    Vec3f q(t2.x * A[0] + t2.y * A[1] + t2.z * A[2],
            t2.x * A[4] + t2.y * A[5] + t2.z * A[6],
            t2.x * A[8] + t2.y * A[9] + t2.z * A[10]);
    Vec3f q2 = q;
    Vec3f nv(-q2.x, -q2.y, -q2.z);
    *v = nv;
    Vec3f col(A[2], A[6], A[10]);
    *u = col;
    Vec3f nu(-u->x, -u->y, -u->z);
    *u = nu;
}
extern "C" void fn_802EE810(char* o, F32* A, F32* B)
{
    fn_802EEBBC(o);
    Vec3f v[2];
    Vec3f u[2];
    int cnt = 1;
    Frame(A, &v[0], &u[0]);
    if (B) {
        cnt = 2;
        Frame(B, &v[1], &u[1]);
    }
    for (char* n = F(char*, o, 0x238); n; n = F(char*, n, 0x6c))
        fn_802EF1C8(o, n, v, u, cnt);
    for (char* n = F(char*, o, 0x254); n; ) {
        char* nx = F(char*, n, 0x2c);
        if (F(int, n, 0x18) != 0 || fn_802EFD9C(o, n) != 0) {
            fn_802F0054(o, n);
            fn_802EFE70(o, n);
        }
        n = nx;
    }
}
