#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000 PPC_POKE=0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x00000000,0x92000010=0x3f800000,0x92000014=0x00000000,0x92000018=0x3f000000,0x9200001c=0x00000000,0x92000020=0x00000000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000 PPC_POKE=0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x00000000,0x92000010=0x3f800000,0x92000014=0x00000000,0x92000018=0x7f7f0906,0x9200001c=0x00000000,0x92000020=0x00000000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000,0x9200000c=0x00000000,0x92000010=0x3f800000,0x92000014=0x00000000,0x92000018=0x7f7f0906,0x9200001c=0x00000000,0x92000020=0x00000000,0x92100000=0x3f800000,0x92100004=0x40a00000,0x92100008=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000,0x9200000c=0x3f19999a,0x92000010=0x00000000,0x92000014=0x3f4ccccd,0x92000018=0x7f7f0906,0x9200001c=0x00000000,0x92000020=0x00000000,0x92100000=0x3fcccccd,0x92100004=0x3f800000,0x92100008=0x3fe66666
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000,0x9200000c=0x00000000,0x92000010=0x00000000,0x92000014=0x00000000,0x92000018=0x7f7f0906,0x9200001c=0x00000000,0x92000020=0x00000000,0x92100000=0x3f800000,0x92100004=0x3f800000,0x92100008=0x3f800000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038412C[], lbl_80384130[], lbl_80384134[];
float fn_8018CF54(float);
}
static inline int Tiny(float x, float one)
{
    union { float f; int i; } u, k;
    u.f = x;
    k.f = one;
    unsigned e = ((unsigned)u.i >> 23) & 0xff;
    if (e != 0)
        return !((unsigned)(e + 0x7f) > (((unsigned)k.i >> 23) & 0xff));
    return 1;
}
extern "C" Vec3f fn_802A49D8(char* o, Vec3f* p)
{
    Vec3f& n = F(Vec3f, o, 0x18);
    Vec3f& A = F(Vec3f, o, 0);
    Vec3f& dir = F(Vec3f, o, 0xc);
    if (n.x != lbl_8038412C[0])
        return Vec3f(-n.x, -n.y, -n.z);
    Vec3f d(p->x - A.x, p->y - A.y, p->z - A.z);
    Vec3f pr(d.x * dir.x, d.y * dir.y, d.z * dir.z);
    float dot = pr.x + pr.y + pr.z;
    Vec3f r(dir.x * dot, dir.y * dot, dir.z * dot);
    Vec3f q(p->x - r.x, p->y - r.y, p->z - r.z);
    Vec3f nn(q.x - A.x, q.y - A.y, q.z - A.z);
    n = nn;
    Vec3f sq(n.x * n.x, n.y * n.y, n.z * n.z);
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    int ok = 0;
    if (!Tiny(len, lbl_80384130[0])) {
        float inv = lbl_80384130[0] / len;
        Vec3f m(n.x * inv, n.y * inv, n.z * inv);
        n = m;
        ok = 1;
    }
    if (!ok) {
        float z = lbl_80384134[0];
        if (dir.x == z && dir.z == z) {
            n.x = lbl_80384130[0];
            n.z = z;
            n.y = z;
        } else {
            n.x = -dir.z;
            n.y = z;
            n.z = -dir.x;
        }
    }
    return n;
}
