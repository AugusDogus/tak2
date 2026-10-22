#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80084FD0(char*, char*, int, Mtx33*, void*, Vec3f*, int, S32*);
void fn_8020DA38(Mtx33*, Mtx33*, F32*, F32*, F32*, F32*, F32*, F32*);   // decompose
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
static inline Vec3f Mul(const Vec3f& a, const Vec3f& b) { return Vec3f(a.x * b.x, a.y * b.y, a.z * b.z); }
static inline void MulM(Mtx33& r, const Mtx33& a, const Mtx33& b)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = a.m[i * 3 + 0] * b.m[0 * 3 + j] + a.m[i * 3 + 1] * b.m[1 * 3 + j] + a.m[i * 3 + 2] * b.m[2 * 3 + j];
}

// Beam weapon update for weapon w (definition *w): get the muzzle frame (fn_80084FD0); if there
// is none or the beam is off, mark it inactive (+0x54). Otherwise keep the previous endpoints
// (+0x58/+0x64), place the new ones (+0x70/+0x7c) at the definition's offsets (+0x50/+0x5c, scaled
// by +0x4c) in the muzzle frame, and rebuild the beam's oriented box: orientation (+0xb0, fixed
// angles +0x14 times the muzzle rotation), centre (+0xd4, offset +0x8 scaled by the muzzle scale)
// and half extents (+0x98, from size +0x20) with the negated corner (+0x8c) and radius (+0xa4).
// The first active frame copies the endpoints to the previous ones (owns its literals).
extern "C" void fn_8007777C(char* w, char* o, int a5, int on, int, int a8, S32* tag)
{
    Mtx33 M;
    char buf[0x28];
    Vec3f pos;
    if (!fn_80084FD0(w, o, a5, &M, buf, &pos, a8, tag)) {
        F(int, w, 0x54) = 0;
        return;
    }
    if (!on) {
        F(int, w, 0x54) = 0;
        return;
    }
    F(Vec3f, w, 0x58) = F(Vec3f, w, 0x70);
    F(Vec3f, w, 0x64) = F(Vec3f, w, 0x7c);
    char* d = F(char*, w, 0);
    float s = F(float, w, 0x4c);
    Vec3f end0 = pos + (F(Vec3f, d, 0x50) * s) * M;
    Vec3f end1 = pos + (F(Vec3f, d, 0x5c) * s) * M;
    Mtx33 rot;
    float sx, sy, sz, k0, k1, k2;
    fn_8020DA38(&M, &rot, &sx, &sy, &sz, &k0, &k1, &k2);
    Vec3f sc(sx, sy, sz);
    F(Vec3f, w, 0xd4) = Mul(sc, F(Vec3f, d, 8)) * M + pos;
    Mtx33 R;
    R.m[0] = 1.0f; R.m[1] = 0.0f; R.m[2] = 0.0f;
    R.m[3] = 0.0f; R.m[4] = 1.0f; R.m[5] = 0.0f;
    R.m[6] = 0.0f; R.m[7] = 0.0f; R.m[8] = 1.0f;
    Vec3f& ang = F(Vec3f, d, 0x14);
    if ((ang * ang).Ref().Sum() > 0.0f) {
        float a = ang.x;
        float s0 = fn_8018D424(a), c0 = fn_8018D25C(a);
        a = ang.y;
        float s1 = fn_8018D424(a), c1 = fn_8018D25C(a);
        a = ang.z;
        float s2 = fn_8018D424(a), c2 = fn_8018D25C(a);
        R.m[0] = c1 * c2;
        R.m[1] = s2;
        R.m[2] = -s1 * c2;
        R.m[3] = -c0 * c1 * s2 + s0 * s1;
        R.m[4] = c0 * c2;
        R.m[5] = c0 * s1 * s2 + s0 * c1;
        R.m[6] = s0 * c1 * s2 + c0 * s1;
        R.m[7] = -s0 * c2;
        R.m[8] = -s0 * s1 * s2 + c0 * c1;
    }
    Mtx33 RB;
    MulM(RB, R, rot);
    F(Mtx33, w, 0xb0) = RB;
    Vec3f hh = Mul(F(Vec3f, d, 0x20), sc) * 0.5f;
    Vec3f e = Mul(hh, sc);
    Vec3f ext(__builtin_fabsf(e.x), __builtin_fabsf(e.y), __builtin_fabsf(e.z));
    F(Vec3f, w, 0x98) = ext;
    F(Vec3f, w, 0x8c) = Vec3f(-F(float, w, 0x98), -F(float, w, 0x9c), -F(float, w, 0xa0));
    F(float, w, 0xa4) = F(Vec3f, w, 0x98).Length();
    F(Vec3f, w, 0x70) = end0;
    F(Vec3f, w, 0x7c) = end1;
    if (!F(int, w, 0x54)) {
        F(Vec3f, w, 0x58) = F(Vec3f, w, 0x70);
        F(Vec3f, w, 0x64) = F(Vec3f, w, 0x7c);
        F(int, w, 0x54) = 1;
    }
}
// ppcdiff-run: PPC_RET=fn_80084FD0=0 PPC_ARGS=a4=1
// ppcdiff-run: PPC_RET=fn_80084FD0=1 PPC_ARGS=a4=0
// ppcdiff-run: PPC_RET=fn_80084FD0=1 PPC_ARGS=a4=1 PPC_POKE=a1+0=0x92600000,0x92600014=0,0x92600018=0,0x9260001c=0,a1+0x54=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80084FD0=1 PPC_ARGS=a4=1 PPC_POKE=a1+0=0x92600000,0x92600014=0x3f000000,0x92600018=0x3f800000,0x9260001c=0xbf000000,a1+0x54=1 PPC_SEEDSTUB=1
