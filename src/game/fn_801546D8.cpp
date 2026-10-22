#include "port/types.h"
// ppcdiff-run: PPC_AFTER=fn_802C1648:a3+4=0 PPC_RET=fn_802C1648=1 PPC_POKE=0x803C5C5C=0,0x803C5C60=0 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_AFTER=fn_802C1648:a3+4=0 PPC_RET=fn_802C1648=1 PPC_POKE=0x803C5C5C=0,0x803C5C60=0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_AFTER=fn_802C1648:a3+4=0 PPC_RET=fn_802C1648=1 PPC_POKE=0x803C5C5C=0,0x803C5C60=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff_c: retmod=fn_802C1648:2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
struct TypeId2 { S32 val; S32 mask; };
extern "C" {
extern TypeId2 lbl_803C5C5C[];
extern F32 lbl_80406F68;   // pi
extern char lbl_8035F4DC[];
int fn_802C1648(char*, Vec3f*, Vec3f*);   // out a2=3 a3=3
void fn_80153B50(char*);
float fn_8018C24C(float, float);
float fn_8018D424(float);    // sinf
float fn_8018D25C(float);    // cosf
void fn_8011512C(char*, const char*, float, int);
void fn_801187FC(char*, int, int, int, int, int);
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline Vec3f ColMul(const F32* m, const Vec3f& d) {
    return Vec3f(d.x * m[0] + d.y * m[1] + d.z * m[2], d.x * m[3] + d.y * m[4] + d.z * m[5], d.x * m[6] + d.y * m[7] + d.z * m[8]);
}
#define G F(char*, p, 0)

// Collision callback: the item hit a wall (normal n at contact pt); bounce-free "stick" onto it
// when it was moving into the wall, and face along the wall.
extern "C" void fn_801546D8(char* p, S32* id, char* other) {
    if ((*id & lbl_803C5C5C[0].mask) != lbl_803C5C5C[0].val) return;
    struct Hit { Vec3f pt; F32 pad; Vec3f n; } h;
    if (fn_802C1648(other, &h.pt, &h.n) == 0) return;
    if (fabsf(h.n.y) > 0.9f) return;
    Vec3f v = F(Vec3f, G, 0x64);
    v.Normalize();
    if ((h.n * v).Ref().Sum() > -0.8f) return;
    fn_80153B50(F(char*, p, 8));
    Vec3f loc = ColMul((F32*)(G + 0x40), h.pt - F(Vec3f, G, 0x34));
    F(float, G, 0x36c) = Atan2(-h.n.x, -h.n.z);
    char* g = G;
    float th = F(float, g, 0x36c);
    F32* m2 = (F32*)(g + 0x40);
    float sn = fn_8018D424(th);
    float cs = fn_8018D25C(th);
    m2[0] = cs;
    m2[2] = -sn;
    m2[1] = 0.0f;
    m2[3] = 0.0f;
    m2[8] = cs;
    m2[5] = 0.0f;
    m2[7] = 0.0f;
    m2[4] = 1.0f;
    m2[6] = sn;
    Vec3f w = loc * F(Mtx33, G, 0x40);
    F(Vec3f, G, 0x34) = h.pt - w;
    F(Vec3f, G, 0x34) += h.n * 0.01f;
    Vec3f* vel = (Vec3f*)(G + 0x64);
    vel->x = 0.0f;
    vel->z = 0.0f;
    vel->y = 0.0f;
    fn_8011512C(G, lbl_8035F4DC, fabsf(h.n.y), 0);
    fn_801187FC(G, 0x1c00, 1, 0, 0, 1);
    F(int, G, 0x42a0) = 1;
}
