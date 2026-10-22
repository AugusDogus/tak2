#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037DC68[];
float fn_8018CF54(float);
void fn_80207E18(void*);
}
extern "C" void fn_80208090(char* o)
{
    Vec3f& A = F(Vec3f, o, 0x2c4);
    Vec3f& B = F(Vec3f, o, 0x394);
    Vec3f p(B.x * A.x, B.y * A.y, B.z * A.z);
    Vec3f n(-p.x, -p.y, -p.z);
    F(Vec3f, o, 0x13c) = n;
    F(Vec3f, o, 0x148) = p;
    Vec3f& q = F(Vec3f, o, 0x148);
    Vec3f sq(q.x * q.x, q.y * q.y, q.z * q.z);
    F(float, o, 0x154) = fn_8018CF54(sq.x + sq.y + sq.z);
    Vec3f c(F(float, o, 0x294) * A.x, F(float, o, 0x298) * A.y, F(float, o, 0x29c) * A.z);
    F(Vec3f, o, 0x288) = c;
    if (F(int, o, 0x270) == 0) {
        Vec3f r = F(Vec3f, o, 0x288) * F(Mtx33, o, 0x40);
        Vec3f s(r.x + F(float, o, 0x34), r.y + F(float, o, 0x38), r.z + F(float, o, 0x3c));
        F(Vec3f, o, 0x27c) = s;
    }
    fn_80207E18(o);
}
