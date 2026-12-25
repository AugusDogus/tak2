#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// TEV stage description and the material cache that compares it (proved by fn_802BCDF0, fn_802BD1B0)
struct TevOrder {
    S32 coord, map, color;
    int operator==(const TevOrder& o) const { return coord == o.coord && map == o.map && color == o.color; }
};
struct TevGen {
    S32 type, src, mtx;
    U8 norm;
    S32 post;
    int operator==(const TevGen& o) const
    {
        return type == o.type && src == o.src && mtx == o.mtx && norm == o.norm && post == o.post;
    }
};
struct TevIn {
    S32 a, b, c, d;
    int operator==(const TevIn& o) const { return a == o.a && b == o.b && c == o.c && d == o.d; }
};
struct TevOp {
    S32 op, bias, scale;
    U8 clamp;
    S32 reg;
    int operator==(const TevOp& o) const
    {
        return op == o.op && bias == o.bias && scale == o.scale && clamp == o.clamp && reg == o.reg;
    }
};
struct TevSwap {
    S32 ras, tex;
    int operator==(const TevSwap& o) const { return ras == o.ras && tex == o.tex; }
};
struct TevStage {
    TevOrder order;                      // +0x00
    TevGen gen;                          // +0x0c
    TevIn cin;                           // +0x20
    TevOp cop;                           // +0x30
    TevIn ain;                           // +0x44
    TevOp aop;                           // +0x54
    TevSwap swap;                        // +0x68
    int operator==(const TevStage& o) const
    {
        return order == o.order && gen == o.gen && cin == o.cin && cop == o.cop && ain == o.ain && aop == o.aop && swap == o.swap;
    }
};
struct TevState {
    char dl[0x400];                      // +0x000 display list
    GP(TevState) next;                   // +0x400
    GP(TevState) prev;                   // +0x404
    U8 nStages, nChans, nTex;            // +0x408
    TevStage st[16];                     // +0x40c
    S32 dlSize0;                         // +0xb0c
    S32 dlSize1;                         // +0xb10
    S32 dlSize;                          // +0xb14
    int operator==(const TevState& o) const
    {
        if (nStages != o.nStages || nChans != o.nChans || nTex != o.nTex) return 0;
        for (int i = 0; i < nStages; i++)
            if (!(st[i] == o.st[i])) return 0;
        return dlSize1 == o.dlSize1;
    }
};
struct TevCache {
    GP(TevState) head;
    GP(TevState) tail;
    S32 f8;
    S32 count;
    char pad[0x38 - 0x10];
    S32 f38;
    void Add(TevState* n)
    {
        if (!head) {
            tail = n;
            head = n;
            n->next = 0;
            n->prev = 0;
        } else {
            n->next = head;
            n->prev = 0;
            head->prev = n;
            head = n;
        }
        count++;
    }
};
extern "C" {
void fn_801BBAA8(int);
void fn_801BADE8(void);
TevState* fn_802BC2C8(TevState*, int, int, int, int);
}
extern "C" TevState* fn_802BD1B0(TevCache* o, int a, int b, int c, int d)
{
    fn_801BBAA8(0x20);
    TevState* n = fn_802BC2C8(PORT_NEW(TevState), a, b, c, o->f38 ? d : 0);
    fn_801BADE8();
    for (TevState* e = o->head; e; e = e->next) {
        if (*e == *n) {
            PORT_DELETE(n);
            return e;
        }
    }
    o->Add(n);
    return n;
}
