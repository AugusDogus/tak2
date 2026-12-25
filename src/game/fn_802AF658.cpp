// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { F32 x, y, z; } Vec3;
void *Skeleton__GetBoneById(void *, int);
void *fn_802AE24C(void *);
int Skeleton__GetBoneModelPosition(void *arg0, int arg1, void *arg2) {
    void *bone;
    F32 *m;
    void *d;
    F32 *pp;
    float x;
    float y;
    float z;
    float X;
    float Y;
    float Z;
    float res[3];
    S32 *ip;
    int ix;
    int iz;
    int iy;
    S32 *out = (S32 *)arg2;
    bone = Skeleton__GetBoneById(arg0, arg1);
    if (bone != 0) {
        m = (F32 *)fn_802AE24C(bone);
        ip = (S32 *)res;
        d = *(GP(void) *)((char *)bone + 0xD8);
        pp = (F32 *)((char *)d + 148);
        x = *(F32 *)((char *)d + 148);
        y = pp[1];
        z = pp[2];
        X = (z * m[8] + (x * m[0] + y * m[4])) + m[12];
        Y = (z * m[9] + (x * m[1] + y * m[5])) + m[13];
        Z = (z * m[10] + (x * m[2] + y * m[6])) + m[14];
        res[0] = X;
        res[1] = Y;
        res[2] = Z;
        ix = *(S32 *)&res[0];
        iy = ip[1];
        iz = ip[2];
        out[0] = ix;
        out[1] = iy;
        out[2] = iz;
    }
}
}
