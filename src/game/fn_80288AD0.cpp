#include "port/types.h"
struct Vec3 { S32 x, y, z; };
struct Node {
    unsigned char b0; unsigned char active; U16 flags;
    S32 id;
    char pad8[4];
    S32 link;                 // 0x0c
    char pad10[0x24 - 0x10];
    Vec3 pos;                 // 0x24
    F32 a, b, c;            // 0x30 0x34 0x38
    F32 mid, half;          // 0x3c 0x40
    F32 k44;                // 0x44
    F32 g, h;               // 0x48 0x4c
    unsigned char mode;       // 0x50
};
extern "C" {
extern const F32 lbl_80383A30[];
extern const F32 lbl_80383A34[];
extern const F32 lbl_80383A38[];
extern GP(S32) lbl_803D6EE0[];
Node* WindMgr__AllocEntry(int type);
void Wind__EvaluateGustStrength(S32* link);
int fn_80288AD0(Vec3* p, float a, float b, int flags, float c, unsigned char mode, float d,
                int type, float e, float g, float h) {
    Node* n = WindMgr__AllocEntry(type);
    if (n == 0) return 0;
    n->active = 1;
    n->flags = flags | (n->flags | 0x31);
    n->pos = *p;
    n->a = a;
    n->b = b;
    n->mid = (d + e) * lbl_80383A30[0];
    n->half = (e - d) * lbl_80383A30[0];
    n->k44 = lbl_80383A34[0];
    n->h = h;
    n->c = c;
    n->g = g;
    n->mode = mode;
    if (c != lbl_80383A38[0] && !(d >= e)) n->mode = mode | 1;
    if (g != lbl_80383A38[0] && !(n->mode & 4)) n->mode |= 2;
    lbl_803D6EE0[0] = &n->link;
    Wind__EvaluateGustStrength(&n->link);
    return n->id;
}
}
