#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037AF60[];
extern const F32 lbl_8037AF64[];
extern const F32 lbl_8037AF70[];
}
static inline Vec3f BV(const F32* B, const Vec3f& v)
{
    float x = v.y * B[1];
    x = v.x * B[0] + x;
    x = v.z * B[2] + x;
    float y = v.y * B[4];
    y = v.x * B[3] + y;
    y = v.z * B[5] + y;
    float z = v.y * B[7];
    z = v.x * B[6] + z;
    z = v.z * B[8] + z;
    return Vec3f(x, y, z);
}
static inline Vec3f BT(const F32* B, const Vec3f& v)
{
    float x = v.y * B[3];
    x = v.x * B[0] + x;
    x = v.z * B[6] + x;
    float y = v.y * B[4];
    y = v.x * B[1] + y;
    y = v.z * B[7] + y;
    float z = v.y * B[5];
    z = v.x * B[2] + z;
    z = v.z * B[8] + z;
    return Vec3f(x, y, z);
}
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x3f800000,0x92100004=0x00000000,0x92100008=0x3f000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x3f800000,0x92100004=0x3f000000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x00000000,0x92000014=0x3e4ccccd,0x92000018=0x40000000,0x9200001c=0x00000000,0x92000020=0x3ecccccd
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3e4ccccd,0x92000010=0x00000000,0x92000014=0x3f800000,0x92000018=0x3ecccccd,0x9200001c=0x00000000,0x92000020=0x40000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000,0x9200000c=0x3f800000,0x92000010=0x3f800000,0x92000014=0x3f800000,0x92000018=0x3f800000,0x9200001c=0x3f800000,0x92000020=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x00000000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=0,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f000000,0x92000010=0x00000000,0x92000014=0x3f800000,0x92000018=0x3f800000,0x9200001c=0x00000000,0x92000020=0x40000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x00000000,0x92100008=0x3f800000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f000000,0x92000010=0x3f800000,0x92000014=0x3f800000,0x92000018=0x3f800000,0x9200001c=0x40000000,0x92000020=0x40000000
extern "C" int fn_801C877C(unsigned n, Vec3f* pts, Vec3f* N, Vec3f* outc, Vec3f* outa)
{
    float one = lbl_8037AF60[0];
    float zero = lbl_8037AF64[0];
    Vec3f U;
    float len = N->Length();
    if (IsZero(len, one)) {
        U = Vec3f(zero, one, zero);
    } else {
        U = *N * (one / len);
    }
    int idx = 0;
    float m = __builtin_fabsf(U.x);
    float ay = __builtin_fabsf(U.y);
    if (!(ay >= m)) {
        m = ay;
        idx = 1;
    }
    float az = __builtin_fabsf(U.z);
    if (!(az >= m))
        idx = 2;
    Vec3f T;
    if (idx == 0)
        T = Vec3f(zero, U.z, -U.y);
    else if (idx == 1)
        T = Vec3f(-U.z, zero, U.x);
    else
        T = Vec3f(U.y, -U.x, zero);
    if (n == 0) {
        outc->x = zero;
        outc->y = zero;
        outc->z = zero;
        *outa = U;
        return 0;
    }
    float l2 = T.Length();
    T = T * (one / l2);
    Vec3f V(T.y * U.z - U.y * T.z, U.x * T.z - T.x * U.z, T.x * U.y - U.x * T.y);
    float B[9];
    B[0] = T.x; B[3] = T.y; B[6] = T.z;
    B[1] = U.x; B[4] = U.y; B[7] = U.z;
    B[2] = V.x; B[5] = V.y; B[8] = V.z;
    outc->x = zero;
    outc->y = zero;
    outc->z = zero;
    for (unsigned i = 0; i < n; i++) {
        Vec3f s(outc->x + pts[i].x, outc->y + pts[i].y, outc->z + pts[i].z);
        *outc = s;
    }
    float k = one / (float)n;
    Vec3f mean(outc->x * k, outc->y * k, outc->z * k);
    *outc = mean;
    float Sxx = zero;
    float Szz = zero;
    float Sxz = zero;
    float Syz = zero;
    float Sxy = zero;
    for (unsigned i = 0; i < n; i++) {
        Vec3f d(pts[i].x - mean.x, pts[i].y - mean.y, pts[i].z - mean.z);
        Vec3f q = BT(B, d);
        Sxx = q.x * q.x + Sxx;
        Sxz = q.x * q.z + Sxz;
        Syz = q.y * q.z + Syz;
        Szz = q.z * q.z + Szz;
        Sxy = q.x * q.y + Sxy;
    }
    if (Sxx < lbl_8037AF70[0] && Szz < lbl_8037AF70[0]) {
        *outa = U;
        return 1;
    }
    float xz2 = Sxz * Sxz;
    Vec3f ax(Sxz * Syz - Szz * Sxy, Sxx * Szz - xz2, Sxz * Sxy - Syz * Sxx);
    if (!(ax.y >= zero))
        ax = Vec3f(-ax.x, -ax.y, -ax.z);
    float l3 = ax.Length();
    if (IsZero(l3, one)) {
        if (Sxx > Szz)
            ax = Vec3f(-Sxx * Sxy, Sxx * Sxx + xz2, -Sxy * Sxz);
        else
            ax = Vec3f(-Sxz * Syz, Szz * Szz + xz2, -Syz * Szz);
        if (!(ax.y >= zero))
            ax = Vec3f(-ax.x, -ax.y, -ax.z);
        float l4 = ax.Length();
        Vec3f v = ax * (one / l4);
        *outa = BV(B, v);
        return 2;
    }
    Vec3f v = ax * (one / l3);
    *outa = BV(B, v);
    return 3;
}
