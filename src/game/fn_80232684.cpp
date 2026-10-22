#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Node {
    U32 w0;
    GP(S32) w1;
    S32 kids[8];
    F32 cx, cy, cz, h;
};
extern "C" {
extern const F32 lbl_8037F8AC[];
extern const F32 lbl_8037F8B0[];
extern F32 lbl_803D56AC[];
}
static inline int Inside(const Vec3f* p, const Node* n)
{
    Vec3f d(p->x - n->cx, p->y - n->cy, p->z - n->cz);
    Vec3f a(__builtin_fabs(d.x), __builtin_fabs(d.y), __builtin_fabs(d.z));
    return !(a.x > n->h) && !(a.y > n->h) && !(a.z > n->h);
}
extern "C" Node* fn_80232684(char* o, Vec3f* p)
{
    char* S = o + 0x70;
    Node* nodes = (Node*)S;
    S32* idxp = &F(int, S, 0x700);
    for (;;) {
        if (Inside(p, &nodes[*idxp]))
            break;
        if (*idxp == 0)
            break;
        *idxp = *idxp - 1;
    }
    if (!Inside(p, &nodes[*idxp]))
        return 0;
    if ((unsigned)*idxp < F(unsigned, o, 0x54)) {
        float K = lbl_8037F8AC[0];
        float K6 = lbl_8037F8B0[0];
        do {
            Node* cur = &nodes[*idxp];
            Vec3f d(p->x - cur->cx, p->y - cur->cy, p->z - cur->cz);
            int code = d.x < K;
            if (d.y < K)
                code |= 2;
            if (d.z < K)
                code |= 4;
            F32* tb = lbl_803D56AC + code * 3;
            float h2 = cur->h * K6;
            Vec3f off(tb[0] * h2, tb[1] * h2, tb[2] * h2);
            Vec3f nc(cur->cx + off.x, cur->cy + off.y, cur->cz + off.z);
            S32* child = (S32*)cur->kids[code];
            Node T;
            if (child) {
                T.w0 = F(unsigned short, child, 2);
                T.w1 = child + 1;
                unsigned mask = F(unsigned short, child, 0);
                S32* src = (S32*)((char*)child + 4 + F(unsigned short, child, 2) * 4);
                int val = F(unsigned short, child, 2);
                for (int k = 0; k < 8; k++) {
                    if (mask & 1) {
                        val = *src;
                        src++;
                    }
                    T.kids[k] = val;
                    mask >>= 1;
                }
            } else {
                T.w0 = 0;
                T.w1 = 0;
                for (int k = 0; k < 8; k++)
                    T.kids[k] = 0;
            }
            T.cx = nc.x;
            T.cy = nc.y;
            T.cz = nc.z;
            T.h = h2;
            nodes[*idxp + 1] = T;
            *idxp = *idxp + 1;
        } while ((unsigned)*idxp < F(unsigned, o, 0x54));
    }
    return &nodes[*idxp];
}
