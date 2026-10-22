#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/nodepool.h"
extern "C" { extern F32 lbl_803816EC[], lbl_803816F0[]; }   // 0.5f, 0.25f

// Same as fn_80257F24 but returning 1 / the recursive result. Insert item (bounds x0 z0 x1 z1 at +0..+0xc) into the quadtree node n (bounds at +0..+0xc, own item list at +0x10
// {head, tail, owns, count}, children +0x20..+0x2c, 0x30-byte nodes from the pool pl): descend into the quadrant of
// the item's centre while the item fits entirely inside the (half size) child box and the child's area stays >= thr;
// otherwise append the item to this node's list (item prev +0x18, next +0x1c, owner +0x10).
extern "C" int fn_80257860(char* n, NodePool* pl, char* item, float thr) {
    float cx = (F(float, n, 0) + F(float, n, 8)) * lbl_803816EC[0];
    float ix = (F(float, item, 0) + F(float, item, 8)) * lbl_803816EC[0];
    float cz = (F(float, n, 4) + F(float, n, 0xc)) * lbl_803816EC[0];
    float iz = (F(float, item, 4) + F(float, item, 0xc)) * lbl_803816EC[0];
    int quad;
    if (!(ix <= cx)) {
        quad = 3;
        if (!(iz <= cz)) quad = 0;
    } else {
        quad = 2;
        if (!(iz <= cz)) quad = 1;
    }
    float half = (F(float, n, 8) - F(float, n, 0)) * lbl_803816EC[0];
    float cz2, cx2;
    float off;
    switch (quad) {
    case 0:
        off = half * lbl_803816F0[0];
        cz2 = (F(float, n, 4) + F(float, n, 0xc)) * lbl_803816EC[0] + off;
        cx2 = (F(float, n, 0) + F(float, n, 8)) * lbl_803816EC[0] + off;
        break;
    case 1:
        off = half * lbl_803816F0[0];
        cz2 = (F(float, n, 4) + F(float, n, 0xc)) * lbl_803816EC[0] + off;
        cx2 = (F(float, n, 0) + F(float, n, 8)) * lbl_803816EC[0] - off;
        break;
    case 2:
        off = half * lbl_803816F0[0];
        cz2 = (F(float, n, 4) + F(float, n, 0xc)) * lbl_803816EC[0] - off;
        cx2 = (F(float, n, 0) + F(float, n, 8)) * lbl_803816EC[0] - off;
        break;
    case 3:
        off = half * lbl_803816F0[0];
        cz2 = (F(float, n, 4) + F(float, n, 0xc)) * lbl_803816EC[0] - off;
        cx2 = (F(float, n, 0) + F(float, n, 8)) * lbl_803816EC[0] + off;
        break;
    }
    float h = half * lbl_803816EC[0];
    Vec4f b;
    Vec4f t = Vec4f(cx2 - h, cz2 - h, cx2 + h, cz2 + h);
    b = t;
    int fits = 0;
    if (!(F(float, item, 0) < b.x) && !(F(float, item, 8) > b.z) && !(F(float, item, 4) < b.y))
        fits = F(float, item, 0xc) <= b.w;
    if (fits) {
        GP(char)* slot = (GP(char)*)(n + 0x20) + quad;
        if (*slot == 0) {
            char* c = 0;
            float area = (b.z - b.x) * (b.w - b.y);
            if (!(area < thr)) {
                char* nn = NpAlloc(pl, 0x30);
                if (nn) {
                    F(int, nn, 0x10) = 0;
                    F(int, nn, 0x14) = 0;
                    F(int, nn, 0x1c) = 0;
                    F(int, nn, 0x18) = 0;
                    F(float, nn, 0) = b.x;
                    F(float, nn, 4) = b.y;
                    F(float, nn, 8) = b.z;
                    F(float, nn, 0xc) = b.w;
                    F(int, nn, 0x20) = 0;
                    F(int, nn, 0x2c) = 0;
                    F(int, nn, 0x28) = 0;
                    F(int, nn, 0x24) = 0;
                    c = nn;
                }
            }
            *slot = c;
            if (c) {
                return fn_80257860(*slot, pl, item, thr);
            }
        } else {
            return fn_80257860(*slot, pl, item, thr);
        }
    }
    F(char*, item, 0x10) = n;
    char* head = F(char*, n, 0x10);
    if (head == 0) {
        F(char*, n, 0x14) = item;
        F(char*, n, 0x10) = item;
        F(int, item, 0x18) = 0;
        F(int, item, 0x1c) = 0;
    } else {
        F(int, item, 0x1c) = 0;
        F(char*, item, 0x18) = F(char*, n, 0x14);
        F(char*, F(char*, n, 0x14), 0x1c) = item;
        F(char*, n, 0x14) = item;
    }
    F(int, n, 0x1c) = F(int, n, 0x1c) + 1;
    return 1;
}
