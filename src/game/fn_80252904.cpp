// ppcdiff-plain: off random pool state: the mark list head (pool+0x30) is rewritten with the caller's stack address M, so the two versions' frame layouts make random-state trials differ by that address only; steered runs give a valid pool and node pool pointer
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=4 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=4 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=5 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=5 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#include "game/rayquery.h"
#include "game/segquery.h"
#include "game/qexclude.h"
extern "C" {
extern char lbl_8037FE78[];
char* fn_8021EC98(char*, char*, char*);   // grid cells of (obj, grid, pool) touched by obj
}
// Collidable object: vptr at +0x30, slot 31 (+0x100) tests it against a cell list and returns result flags (bit 0 retry, bit 2 stop).
struct Col { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS7(d) virtual int Collide(char*, char*, int); };

// Take a mark handle on the pool (second half of QueryExclude).
struct PoolMark { S32 w[5]; };   // 0x14-byte pool mark (node, prev mark, next, top, ...)
static inline void MarkAcquire(char* M, char* pool) {
    int top = F(int, pool, 0xc);
    char* n;
    if ((unsigned)(top + 0x14) >= F(unsigned, pool, 0x14)) {
        n = 0;
    } else {
        n = F(char*, pool, 0) + top;
        F(int, n, 4) = F(int, pool, 0x10);
        int t = F(int, pool, 0xc);
        F(int, pool, 0x10) = t;
        F(int, pool, 0xc) = t + 0x14;
        F(int, n, 8) = t + 0x14;
        F(int, n, 0xc) = F(int, pool, 0xc);
    }
    if (n) {
        fn_80181434(n, pool);
        F(char*, M, 0) = n;
        F(int, M, 8) = 0;
        F(char*, M, 4) = F(char*, pool, 0x30);
        F(int, M, 0x10) = top;
        F(int, M, 0xc) = F(int, pool, 0xc);
        F(char*, F(char*, pool, 0x30), 8) = M;
        F(char*, pool, 0x30) = M;
    }
}

// Run the object's collision callback against one cell list node: mark, call, reset the pool, release the mark; true when it asked to stop.
static inline bool TestNode(char* obj, char* grid, char* node, char* M, unsigned& flags) {
    MarkRelease(M);
    MarkAcquire(M, lbl_80405750 + 4);
    flags |= ((Col*)obj)->Collide(grid, node, 0);
    SegPoolReset();
    MarkRelease(M);
    return (flags & 4) != 0;
}

// Collide obj against the world cell lists (static grid at mgr+0x1088, then the dynamic list at mgr+0x38), collecting the cell nodes that
// matched on a chain at (*out)+0x14; repeats up to 5 times while the callback asks for another pass. Returns the OR of the result flags.
extern "C" int fn_80252904(char* unused, char* obj, GP(char)* out) {
    char* mgr = lbl_80405750;
    char* pool = mgr + 4;
    SegPoolReset();
    char* n;
    if (pool) {
        int top = F(int, pool, 0xc);
        if ((unsigned)(top + 0x18) >= F(unsigned, pool, 0x14)) {
            n = 0;
        } else {
            n = F(char*, mgr, 4) + top;
            F(int, n, 4) = F(int, pool, 0x10);
            int t = F(int, pool, 0xc);
            F(int, pool, 0x10) = t;
            F(int, pool, 0xc) = t + 0x18;
            F(int, n, 8) = t + 0x18;
            F(int, n, 0xc) = F(int, pool, 0xc);
        }
        if (n) { F(char*, n, 0) = pool; F(void*, n, 0x10) = lbl_80344E50; F(int, n, 0x14) = 0; }
    } else {
        n = (char*)fn_801BB8D8(0x18);
        F(char*, n, 0x14) = pool;
        F(char*, n, 0) = pool;
        F(void*, n, 0x10) = lbl_80344E50;
    }
    *out = n;
    if (!n) return 0;
    PORT_TEMP0(PoolMark, mk);   // linked into the pool's mark list (+0x30): must be guest memory
    char* M = (char*)&mk;
    F(int, M, 0) = 0; F(int, M, 0xc) = 0; F(int, M, 0x10) = -1; F(int, M, 4) = 0; F(int, M, 8) = 0;
    unsigned flags = 0;
    int iter = 0;
    do {
        flags &= ~1u;
        char* list = fn_8021EC98(obj, lbl_80405750 + 0x1088, lbl_80405750 + 4);
        if (list && F(int, list, 0x1c)) {
            char* head = list + 0x1c;
            char* cur;
            do {
                char* e = F(char*, head, 0);
                cur = list;
                if (F(int, e, 0x28)) {
                    char* mg = lbl_80405750;
                    char* p = mg + 4;
                    char* c;
                    if (p) {
                        int top = F(int, p, 0xc);
                        if ((unsigned)(top + 0x34) >= F(unsigned, p, 0x14)) {
                            c = 0;
                        } else {
                            c = F(char*, mg, 4) + top;
                            F(int, c, 4) = F(int, p, 0x10);
                            int t = F(int, p, 0xc);
                            F(int, p, 0x10) = t;
                            F(int, p, 0xc) = t + 0x34;
                            F(int, c, 8) = t + 0x34;
                            F(int, c, 0xc) = F(int, p, 0xc);
                        }
                        if (c) {
                            F(char*, c, 0) = p; F(void*, c, 0x10) = lbl_8037FE78;
                            F(int, c, 0x14) = 0; F(int, c, 0x18) = 0; F(int, c, 0x1c) = 0; F(int, c, 0x20) = 0;
                            F(int, c, 0x24) = 0; F(int, c, 0x28) = 0; F(int, c, 0x30) = 0;
                        }
                    } else {
                        c = (char*)fn_801BB8D8(0x34);
                        F(char*, c, 0x30) = p;
                        F(char*, c, 0) = p;
                        F(void*, c, 0x10) = lbl_8037FE78;
                        F(char*, c, 0x14) = p; F(char*, c, 0x18) = p; F(char*, c, 0x1c) = p; F(char*, c, 0x20) = p;
                        F(char*, c, 0x24) = p; F(char*, c, 0x28) = p;
                    }
                    if (c) {
                        cur = c;
                        char* prev = F(char*, e, 0x24);
                        if (prev) F(char*, prev, 0x28) = F(char*, e, 0x28);
                        else F(char*, head, 0) = F(char*, e, 0x28);
                        char* next = F(char*, e, 0x28);
                        if (next) F(char*, next, 0x24) = F(char*, e, 0x24);
                        F(int, e, 0x28) = 0;
                        F(char*, e, 0x20) = c;
                        F(int, e, 0x24) = 0;
                        F(char*, c, 0x1c) = e;
                        F(int, c, 0x14) = F(int, list, 0x14);
                        F(int, c, 0x18) = F(int, list, 0x18);
                    }
                }
                if (TestNode(obj, lbl_80405750 + 0x1088, cur, M, flags)) {
                    MarkRelease(M);
                    return flags;
                }
                char* o = *out;
                F(int, cur, 0x24) = 0;
                F(int, cur, 0x28) = F(int, o, 0x14);
                F(char*, cur, 0x20) = o;
                F(int, cur, 0x30) = 1;
                F(char*, o, 0x14) = cur;
            } while (cur != list);
        }
        char* l2 = fn_8021EC98(obj, lbl_80405750 + 0x38, lbl_80405750 + 4);
        if (l2) {
            if (TestNode(obj, lbl_80405750 + 0x38, l2, M, flags)) {
                MarkRelease(M);
                return flags;
            }
            char* o = *out;
            F(int, l2, 0x24) = 0;
            F(int, l2, 0x28) = F(int, o, 0x14);
            F(int, l2, 0x30) = 1;
            F(char*, l2, 0x20) = o;
            F(char*, o, 0x14) = l2;
        }
    } while ((flags & 1) && ++iter <= 4);
    MarkRelease(M);
    return flags;
}
