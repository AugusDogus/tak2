// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1,0x92800028=0x92800100,0x92800128=0 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1,0x92800028=0 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x10,0x92100004=0x92300000,a1+0x364=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+0xc=0x500
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+4=0x40
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+0xc=0x500;fn_8021D378:a2+4=0x40
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x364=1 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a2+0=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
extern GP(char) lbl_80405750;               // collision manager (+4 the query node pool)
extern char lbl_80344E50[];              // vtable of a query result node
void* fn_801BB8D8(int);                  // new
void fn_8021D378(void*, void*, void*, void*);   // overlap query: fills node+0x14 with the hit list
}
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS1(d) virtual void PreTick(); virtual void Tick(float dt); virtual void PostTick(float dt);
             VS3(e) virtual void Touch(U32 other, char* hit, int z); };
struct Node { char pad[0x10]; virtual void Destroy(int mode); };
// Per-frame tick of a touch-sensitive object (p): its age (p+0x358) advances, its pre-tick and tick virtuals run,
// the query pool is reset, and with touching enabled (p+0x364) an overlap query is made from a pool node; every
// hit (list node+0x14, next at +0x28) is reported to the Touch virtual. A node without hits is returned to the
// pool. The post-tick virtual ends the frame.
extern "C" void fn_800A17F0(char* p, float dt)
{
    F(F32, p, 0x358) = F(F32, p, 0x358) + lbl_803D5278;
    F(S32, p, 0x35c) = 0;
    ((Obj*)p)->PreTick();
    ((Obj*)p)->Tick(dt);
    char* mgr = lbl_80405750;
    char* pool = mgr + 4;
    char* blk = F(GP(char), pool, 0x30);
    U32 limit = F(U32, pool, 8);
    U32 top = F(U32, blk, 0xc);
    F(U32, pool, 0xc) = top;
    U32 prev = F(U32, blk, 0x10);
    F(U32, pool, 0x14) = limit;
    F(U32, pool, 0x10) = prev;
    if (F(S32, p, 0x364) != 0) {
        char* n;
        if (pool != 0) {
            if (top + 0x18 >= limit) {
                n = 0;
            } else {
                n = F(GP(char), mgr, 4) + top;
                F(U32, n, 4) = prev;
                U32 t = F(U32, pool, 0xc);
                F(U32, pool, 0x10) = t;
                F(U32, pool, 0xc) = t + 0x18;
                F(U32, n, 8) = t + 0x18;
                F(U32, n, 0xc) = F(U32, pool, 0xc);
            }
            if (n != 0) {
                F(S32, n, 0x14) = 0;
                F(GP(char), n, 0x10) = lbl_80344E50;
                F(GP(char), n, 0) = pool;
            }
        } else {
            n = (char*)fn_801BB8D8(0x18);
            F(GP(char), n, 0) = pool;
            F(GP(char), n, 0x14) = pool;
            F(GP(char), n, 0x10) = lbl_80344E50;
        }
        char* res;
        if (n == 0) {
            res = 0;
        } else {
            fn_8021D378(mgr, n, pool, p);
            if (F(GP(char), n, 0x14) == 0) {
                if (F(GP(char), n, 0) != 0) {
                    ((Node*)n)->Destroy(2);
                    char* pl = F(GP(char), n, 0);
                    if (F(S32, n, 0xc) == F(S32, pl, 0xc)) {
                        S32 v = F(S32, n, 4);
                        F(S32, pl, 0x10) = v;
                        if (v == -1) {
                            F(S32, pl, 0xc) = 0;
                        } else {
                            char* q = F(GP(char), pl, 0) + v;
                            U32 w = F(U32, q, 0xc);
                            F(U32, pl, 0xc) = w;
                            F(U32, q, 8) = w;
                        }
                    } else {
                        char* q = F(GP(char), pl, 0) + F(S32, n, 8);
                        F(U32, q, 4) = F(U32, n, 4);
                        S32 v = F(S32, n, 4);
                        if (v != -1) {
                            char* q2 = F(GP(char), pl, 0) + v;
                            F(U32, q2, 8) = F(U32, n, 8);
                        }
                    }
                } else {
                    ((Node*)n)->Destroy(3);
                }
                res = 0;
            } else {
                res = n;
            }
        }
        if (res != 0) {
            for (char* it = F(GP(char), res, 0x14); it != 0; it = F(GP(char), it, 0x28))
                ((Obj*)p)->Touch(F(U32, it, 0x18), it, 0);
        }
    }
    ((Obj*)p)->PostTick(dt);
}
