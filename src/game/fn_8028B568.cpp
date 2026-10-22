#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern Vec3f lbl_803D60DC[8];
extern char lbl_8040581C[1];
void fn_802992B4(int);
void fn_802993F8(int);
void fn_802B22BC(int, int, int, int, int, int, int);
void fn_802B2524(int, int);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void fn_802BA170(void);
void fn_802B97D8(void*);
void fn_802B5854(void*, void*, void*);
void fn_8029AB8C(void*, int, int);
void fn_802BA254(void);
void fn_802B256C(void);
void fn_8029939C(void);
void fn_80299504(void);
}
static inline Vec3f Xf(const Vec3f& v, const F32* m)
{
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
extern "C" void fn_8028B568(char* o, void* arg)
{
    fn_802992B4(0);
    fn_802993F8(2);
    fn_802B22BC(0, 1, F(int, o, 0x4c), 2, 0, 0, 1);
    fn_802B2524(0, 0);
    fn_802B2524(0, 1);
    fn_802B2524(0, 2);
    fn_802B2524(0, 3);
    fn_802B2524(0, 4);
    fn_802B2524(0, 5);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA170();
    fn_802B97D8(F(char*, o, 0x40) + 0xc);
    fn_802B97D8(F(char*, o, 0x44) + 0xc);
    int off = 0;
    for (int k = 0; k < 8; k++) {
        char* s = F(char*, o, 0x3c) + off + 0x104;
        off += 0xc;
        Vec3f r = Xf(F(Vec3f, s, 0), (F32*)(F(char*, o, 0x48) + 0xc));
        lbl_803D60DC[k] = r;
    }
    Vec3f* A = lbl_803D60DC;
    fn_802B5854(&A[0], &A[1], lbl_8040581C);
    fn_802B5854(&A[1], &A[2], lbl_8040581C);
    fn_802B5854(&A[2], &A[3], lbl_8040581C);
    fn_802B5854(&A[3], &A[0], lbl_8040581C);
    fn_802B5854(&A[4], &A[5], lbl_8040581C);
    fn_802B5854(&A[5], &A[6], lbl_8040581C);
    fn_802B5854(&A[6], &A[7], lbl_8040581C);
    fn_802B5854(&A[7], &A[4], lbl_8040581C);
    fn_802B5854(&A[0], &A[4], lbl_8040581C);
    fn_802B5854(&A[1], &A[5], lbl_8040581C);
    fn_802B5854(&A[2], &A[6], lbl_8040581C);
    fn_802B5854(&A[3], &A[7], lbl_8040581C);
    fn_8029AB8C(arg, 0, 0);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA254();
    fn_802B256C();
    fn_8029939C();
    fn_80299504();
}
