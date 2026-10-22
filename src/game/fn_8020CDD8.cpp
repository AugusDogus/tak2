#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037ECC4[];
float fn_8018CF54(float);
}
static inline float Len(const Vec3f& v)
{
    Vec3f sq(v.x * v.x, v.y * v.y, v.z * v.z);
    return fn_8018CF54(sq.x + sq.y + sq.z);
}
extern "C" void fn_8020CDD8(F32* m)
{
    Vec3f A0(m[0], m[3], m[6]);
    Vec3f A = A0;
    Vec3f B0(m[1], m[4], m[7]);
    Vec3f B = B0;
    float one = lbl_8037ECC4[0];
    float inv = one / Len(A);
    Vec3f An(A.x * inv, A.y * inv, A.z * inv);
    A = An;
    Vec3f N0(A.y * B.z - B.y * A.z, B.x * A.z - A.x * B.z, A.x * B.y - B.x * A.y);
    Vec3f N = N0;
    float inv2 = one / Len(N);
    Vec3f Nn(N.x * inv2, N.y * inv2, N.z * inv2);
    N = Nn;
    Vec3f D0(N.y * A.z - A.y * N.z, A.x * N.z - N.x * A.z, N.x * A.y - A.x * N.y);
    Vec3f D = D0;
    m[0] = A.x;
    m[8] = N.z;
    m[3] = A.y;
    m[6] = A.z;
    m[1] = D.x;
    m[4] = D.y;
    m[7] = D.z;
    m[2] = N.x;
    m[5] = N.y;
}
