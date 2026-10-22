#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80383404[];
}
static inline Vec3f ToLocal(const Vec3f& v, const F32* M)
{
    float x = v.y * M[1];
    x = v.x * M[0] + x;
    x = v.z * M[2] + x;
    float y = v.y * M[4];
    y = v.x * M[3] + y;
    y = v.z * M[5] + y;
    float z = v.y * M[7];
    z = v.x * M[6] + z;
    z = v.z * M[8] + z;
    return Vec3f(x, y, z);
}
static inline Vec3f ToWorld(const Vec3f& v, const F32* M)
{
    float x = v.y * M[3];
    x = v.x * M[0] + x;
    x = v.z * M[6] + x;
    float y = v.y * M[4];
    y = v.x * M[1] + y;
    y = v.z * M[7] + y;
    float z = v.y * M[5];
    z = v.x * M[2] + z;
    z = v.z * M[8] + z;
    return Vec3f(x, y, z);
}
extern "C" void fn_8027F898(char* o, char* b, int idx, int mode)
{
    unsigned short vi = F(U16*, F(char*, o, 4), 0x14)[idx];
    char* vert = F(char*, o, 0xc) + vi * 0x24;
    Vec3f* pos = (Vec3f*)(vert + 4);
    const F32* M = F(F32*, b, 0x20);
    Vec3f c = F(Vec3f, F(char*, b, 0x24), 0);
    Vec3f rel(pos->x - c.x, pos->y - c.y, pos->z - c.z);
    Vec3f V = ToLocal(rel, M);
    Vec3f H = F(Vec3f, b, 0x10);
    float r = F(float, vert, 0x1c);
    H = Vec3f(H.x + r, H.y + r, H.z + r);
    if (!(V.x > -H.x))
        return;
    if (!(V.x < H.x))
        return;
    if (!(V.z > -H.z))
        return;
    if (!(V.z < H.z))
        return;
    if (!(V.y > -H.y))
        return;
    if (!(V.y < H.y))
        return;
    if (mode) {
        Vec3f* Dp = (Vec3f*)(F(char*, o, 0x44) + 0x40);
        Vec3f Dl = ToLocal(*Dp, M);
        Vec3f Hs = H;
        if (!(Dl.x >= lbl_80383404[0]))
            Hs.x = -Hs.x;
        if (!(Dl.y >= lbl_80383404[0]))
            Hs.y = -Hs.y;
        if (!(Dl.z >= lbl_80383404[0]))
            Hs.z = -Hs.z;
        Vec3f W = ToWorld(Hs, M);
        Vec3f Hw(W.x + c.x, W.y + c.y, W.z + c.z);
        Vec3f q(Hw.x - pos->x, Hw.y - pos->y, Hw.z - pos->z);
        Vec3f* D2 = (Vec3f*)(F(char*, o, 0x44) + 0x40);
        Vec3f p(D2->x * q.x, D2->y * q.y, D2->z * q.z);
        float d = p.x + p.y + p.z;
        if (!(d > lbl_80383404[0]))
            return;
        Vec3f s(D2->x * d, D2->y * d, D2->z * d);
        Vec3f np(pos->x + s.x, pos->y + s.y, pos->z + s.z);
        *pos = np;
    } else {
        float dist[6];
        dist[0] = V.x + H.x;
        dist[1] = V.y + H.y;
        dist[2] = V.z + H.z;
        dist[3] = H.x - V.x;
        dist[4] = H.y - V.y;
        dist[5] = H.z - V.z;
        int best = 0;
        for (int i = 1; i < 6; i++)
            if (dist[i] < dist[best])
                best = i;
        switch (best) {
        case 0:
            V.x = -H.x;
            break;
        case 1:
            V.y = -H.y;
            break;
        case 2:
            V.z = -H.z;
            break;
        case 3:
            V.x = H.x;
            break;
        case 4:
            V.y = H.y;
            break;
        default:
            V.z = H.z;
            break;
        }
        Vec3f W = ToWorld(V, M);
        Vec3f np(W.x + c.x, W.y + c.y, W.z + c.z);
        *pos = np;
    }
}
