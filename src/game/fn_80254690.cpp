#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8023E000=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
#define F(T, p, off) PORT_F(T, p, off)
#include "game/array.h"
#include "game/nodepool.h"   // NP_NEW / NP_DEL / NP_NEW_OBJ: the game allocator on the host
extern "C" {
extern GP(char) lbl_80405750;               // engine globals (+0x10e4: world)
extern GP(char) lbl_80405778;
extern F32 lbl_80380C48[];             // 0.0f
int fn_8023E000(char*, int, char*);
void fn_80246AA8(char*, int);
}

// Free list of 0x20-byte nodes (head, node count per block, array of the blocks).
struct Pool {
    GP(char) head;
    S32 count;
    GP(Array<GP(char)>) blocks;
};

// Append to the block array (same growth sequence as Array::Insert); false if allocation failed.
static inline int AddBlock(Array<GP(char)>* a, char* const& v) {
    int n = a->count;
    if (n == a->cap) {
        int oldSize = n * 4;
        int newSize = (n + a->grow) * 4;
        GP(char)* nd = (GP(char)*)NP_NEW(newSize);
        if (!nd) return 0;
        if (a->data) {
            memcpy(nd, a->data, oldSize);
            if (a->data) NP_DEL(a->data);
        }
        a->data = nd;
        a->cap = a->cap + a->grow;
        if (a->clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
    }
    GP(char)* d = a->data;
    GP(char)* at = d + n;
    int tail = a->count - n;
    if (tail) memmove(at + 1, at, tail * 4);
    d[n] = v;
    a->count++;
    return 1;
}

// Allocate one more block of nodes and thread it onto the free list.
static inline int Grow(Pool* pl) {
    int cnt = pl->count;
    char* blk = NP_NEW(cnt * 32);
    if (!blk) return 0;
    if (!AddBlock(pl->blocks, blk)) return 0;
    char* first;   // left uninitialised, like the original (cnt == 0 would write through garbage)
    char* last;
    char* n = blk;
    for (unsigned i = 0; i < (unsigned)cnt; i++) {
        if (i == 0) first = n;
        if ((int)i == cnt - 1) last = n;
        F(GP(char), n, 0) = n + 0x20;
        n += 0x20;
    }
    F(GP(char), last, 0) = pl->head;
    pl->head = first;
    return 1;
}

struct Raw18 { S32 w[6]; };

// Take a node from the world's pool (growing it on demand), initialise it and register it in
// the world's node array (+0x50).
extern "C" void fn_80254690(char* o, int arg) {
    if (fn_8023E000(o + 0x20, arg, o + 0x2c) == 0) {}
    if (fn_8023E000(o + 0x50, arg, o + 0x5c) != 0) return;
    fn_8023E000(o + 0x38, arg, o + 0x44);
    fn_80246AA8(lbl_80405778 + 0x80, arg);
    char* w = F(GP(char), lbl_80405750, 0x10e4);
    Pool* pl = (Pool*)(w + 0x40);
    if (pl->blocks == 0) {
        int cnt = pl->count;
        Array<GP(char)>* a;
        if (cnt == 0) {
            a = (Array<GP(char)>*)NP_NEW_OBJ(Raw18);
            a->data = (GP(char)*)NP_NEW(4);
            a->cap = 1;
            a->count = 0;
            a->grow = 0;
            a->clearOnFree = 0;
            a->f14 = 0;
        } else {
            a = (Array<GP(char)>*)NP_NEW_OBJ(Raw18);
            a->data = (GP(char)*)NP_NEW(0x20);
            a->cap = 8;
            a->grow = 4;
            a->f14 = 0;
            a->count = 0;
            a->clearOnFree = 0;
        }
        pl->blocks = a;
        Grow(pl);
    }
    char* node;
    if (pl->head == 0) {
        if (pl->count == 0 || !Grow(pl)) return;
    }
    node = pl->head;
    pl->head = F(GP(char), node, 0);
    if (node == 0) return;
    float z = lbl_80380C48[0];
    F(S32, node, 0x10) = 0;
    F(F32, node, 0xc) = z;
    F(S32, node, 0x14) = arg;
    F(F32, node, 0) = z;
    F(F32, node, 4) = z;
    F(F32, node, 8) = z;
    AddBlock(F(GP(Array<GP(char)>), w, 0x50), node);
}
