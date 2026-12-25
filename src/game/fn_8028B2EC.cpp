// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void ShadowMgr__RemoveLightFromAll(void *);
void ShadowMgr__AddLightToAll(void *);

typedef struct { char pad[0x14]; GP(void) head; char pad2[0x54 - 0x18]; GP(void) cached; char pad3[0x8C - 0x58]; S32 flag; } SL;
extern SL lbl_803D6224[];

typedef struct { F32 x, y, z; } V3;
typedef struct LNode { GP(LNode) next; S32 flags; char pad[4]; F32 c; char pad2[12]; F32 x; F32 y; F32 z; } LNode;

void SceneLights__RebuildCache(void) {
    V3 sp8;
    V3 *q;
    V3 *p;
    LNode *node;
    void *old;
    void *nw;
    float best;
    float best0;
    float d2;
    float fx;
    float fy;
    float fz;
    if (lbl_803D6224[0].flag != 0)
        return;
    node = (LNode *)lbl_803D6224[0].head;
    old = lbl_803D6224[0].cached;
    lbl_803D6224[0].cached = 0;
    best = 0.0f;
    if (node != 0) {
        best0 = best;
        q = &sp8;
        do {
            if ((node->flags & 5) != 5)
                goto next;
            p = (V3 *)((char *)node + 0x1C);
            fx = node->x;
            fy = p->y;
            fz = p->z;
            sp8.x = fx * fx;
            sp8.y = fy * fy;
            sp8.z = fz * fz;
            d2 = sp8.x + q->y + q->z;
            if (d2 <= best)
                goto next;
            if (node->c <= best0)
                goto next;
            best = d2;
            lbl_803D6224[0].cached = (void *)((char *)node + 4);
next:
            node = node->next;
        } while (node != 0);
    }
    if (old == lbl_803D6224[0].cached)
        return;
    if (old != 0)
        ShadowMgr__RemoveLightFromAll(old);
    nw = lbl_803D6224[0].cached;
    if (nw != 0)
        ShadowMgr__AddLightToAll(nw);
}
}
