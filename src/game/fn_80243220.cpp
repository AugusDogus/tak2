// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1,0x92002328=2,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=1,0x92002528=2
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2,0x92002328=0,0x92002528=1
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=1,fn_80244D8C=1,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=0,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=2,0x92002528=1
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=3,fn_80244D8C=3,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1,0x92002328=0,0x92002528=2
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=0,0x92002528=1
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2,0x92002328=2,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=1,fn_80244D8C=1,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002200,0x92001054=0x92001080,0x92001080=0x92002400,0x92001094=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0,0x92002328=1,0x92002528=0
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=1,fn_80244D8C=1,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=4,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1
// ppcdiff-run: PPC_RET=fn_80243944=4,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=4,fn_80244D8C=4,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=2,fn_802447A4=4,fn_80244D8C=4,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=4,fn_802447A4=0,fn_80244D8C=0,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=1
// ppcdiff-run: PPC_RET=fn_80243944=0,fn_802447A4=4,fn_80244D8C=4,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=2
// ppcdiff-run: PPC_RET=fn_80243944=3,fn_802447A4=3,fn_80244D8C=3,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=1 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
// ppcdiff-run: PPC_RET=fn_80243944=1,fn_802447A4=2,fn_80244D8C=2,fn_802453C8=0 PPC_AFTER=fn_8023DE0C:a1+0=0;fn_80243944:a2+0>+0x14=0 PPC_POKE=a1+0=0x92001000,0x92001000=0x92002000,0x92001014=0x92001040,0x92001040=0x92002000,0x92001054=0,0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92200000,0x92002128=0
#include "port/types.h"
#include "math/vec.h"
#include "game/segquery.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_8023DE0C(char* list, char* owner);          // out a1=4
void fn_8023DE2C(char* list, int flags);            // in a1=4
void fn_8023DEF8(char* list, char* obj);            // in a1=4
void fn_8023E5B8(char* node, char* list, int);      // in a2=4
int fn_80243944(char* t, char* q, char* obj, char* list, char* node);        // in a4=4
int fn_802447A4(char* t, char* q, char* obj, char* list, char* node);        // in a4=4
int fn_80244D8C(char* t, char* q, char* obj, char* list, char* node, char* list2);   // in a4=4 a6=4
int fn_802453C8(char* t, char* q, char* obj, char* list, char* node);        // in a4=4
extern unsigned lbl_8040706C, lbl_80407070, lbl_80407084, lbl_80407088, lbl_8040708C, lbl_80407090;
}
struct List4 { S32 w[4]; };

// Classifies the objects of the broad-phase list t[0] by their flags into three groups (L0/L1/L2) and resolves the pair
// tests of the group members against the query record *out (a pool node that is allocated here) until a result bit of mask
// lbl_80407090 is raised (early exit, returns 2). Returns 1 if the final result has the bit lbl_8040708C, else 0; 0 and
// *out cleared when the query record has no result.
extern "C" int fn_80243220(char* t, GP(char)* out) {
    SegPoolReset();
    char* n = 0;
    {
        char* mgr = lbl_80405750;
        char* pool = mgr + 4;
        if (pool) {
            int top = F(int, pool, 0xc);
            if ((unsigned)(top + 0x18) >= (unsigned)F(unsigned, pool, 0x8)) {
                n = 0;
            } else {
                n = F(char*, pool, 0) + top;
                F(int, n, 0x4) = F(int, pool, 0x10);
                int t2 = F(int, pool, 0xc);
                F(int, pool, 0x10) = t2;
                F(int, pool, 0xc) = t2 + 0x18;
                F(int, n, 0x8) = t2 + 0x18;
                F(int, n, 0xc) = F(int, pool, 0xc);
            }
            if (n) { F(int, n, 0x14) = 0; F(void*, n, 0x10) = lbl_80344E50; F(char*, n, 0) = pool; }
        } else {
            n = (char*)fn_801BB8D8(0x18);
            F(char*, n, 0) = pool;
            F(char*, n, 0x14) = pool;
            F(void*, n, 0x10) = lbl_80344E50;
        }
    }
    *out = n;
    if (!n) return 0;
    PORT_TEMP0(List4, l0); PORT_TEMP0(List4, l1); PORT_TEMP0(List4, l2); PORT_TEMP0(List4, l3); PORT_TEMP0(List4, l4); PORT_TEMP0(List4, l5);
    char* L0 = (char*)&l0; char* L1 = (char*)&l1; char* L2 = (char*)&l2; char* L3 = (char*)&l3; char* L4 = (char*)&l4; char* L5 = (char*)&l5;
    fn_8023DE0C(L0, F(char*, t, 4));
    fn_8023DE0C(L1, F(char*, t, 4));
    fn_8023DE0C(L2, F(char*, t, 4));
    fn_8023DE0C(L3, F(char*, t, 4));
    fn_8023DE0C(L4, F(char*, t, 4));
    fn_8023DE0C(L5, F(char*, t, 4));
    unsigned acc;
    int ret;
    char* p;
    for (p = F(char*, t, 0); p; p = F(char*, p, 0x14)) {
        char* obj = F(char*, p, 0);
        unsigned fl = F(unsigned, obj, 0x128);
        if (fl & lbl_8040706C) fn_8023DEF8(L0, obj);
        else if (fl & lbl_80407070) fn_8023DEF8(L1, obj);
        else fn_8023DEF8(L2, obj);
    }
    acc = lbl_80407084;
    unsigned M90 = lbl_80407090;
    p = 0;
    for (;;) {
        p = p ? F(char*, p, 0x14) : F(char*, L1, 0);
        if (!p) break;
        acc |= fn_80243944(t, (char*)out, F(char*, p, 0), L1, p);
        if (acc & M90) goto early;
    }
    {
        int pass = 0;
        for (;;) {
            p = F(char*, L2, 0);
            if (p) {
                unsigned M88 = lbl_80407088;
                M90 = lbl_80407090;
                while (p) {
                    char* o = F(char*, p, 0);
                    acc = (acc & ~M88) | fn_80243944(t, (char*)out, o, L1, 0);
                    if (acc & M90) goto early;
                    acc |= fn_802447A4(t, (char*)out, o, L4, 0);
                    if (acc & M90) goto early;
                    acc |= fn_80244D8C(t, (char*)out, o, L5, 0, L4);
                    if (acc & M90) goto early;
                    acc |= fn_80244D8C(t, (char*)out, o, L2, p, L4);
                    if (acc & M90) goto early;
                    if (acc & M88) {
                        p = F(char*, p, 0x14);
                    } else {
                        char* nx = F(char*, p, 0x14);
                        fn_8023E5B8(p, L3, 0);
                        p = nx;
                    }
                }
            }
            p = F(char*, L4, 0);
            if (p) {
                M90 = lbl_80407090;
                do {
                    char* o = F(char*, p, 0);
                    acc |= fn_80243944(t, (char*)out, o, L1, 0);
                    if (acc & M90) goto early;
                    acc |= fn_802447A4(t, (char*)out, o, L4, p);
                    if (acc & M90) goto early;
                    acc |= fn_80244D8C(t, (char*)out, o, L5, 0, L4);
                    if (acc & M90) goto early;
                    fn_8023E5B8(p, L2, 0);
                    p = F(char*, L4, 0);
                } while (p);
            }
            if (F(int, L2, 0) == 0) break;
            int nextpass = pass + 1;
            p = F(char*, L3, 0);
            while (p) {
                fn_8023E5B8(p, L5, 0);
                p = F(char*, L3, 0);
            }
            pass = nextpass;
            if (pass > 4) break;
        }
        if (pass > 4) {
            M90 = lbl_80407090;
            p = 0;
            for (;;) {
                p = p ? F(char*, p, 0x14) : F(char*, L2, 0);
                if (!p) break;
                acc |= fn_80243944(t, (char*)out, F(char*, p, 0), L1, 0);
                if (acc & M90) goto early;
            }
        }
    }
    p = F(char*, L3, 0);
    while (p) { fn_8023E5B8(p, L1, 0); p = F(char*, L3, 0); }
    p = F(char*, L2, 0);
    while (p) { fn_8023E5B8(p, L1, 0); p = F(char*, L2, 0); }
    p = F(char*, L5, 0);
    while (p) { fn_8023E5B8(p, L1, 0); p = F(char*, L5, 0); }
    p = 0;
    for (;;) {
        p = p ? F(char*, p, 0x14) : F(char*, L0, 0);
        if (!p) break;
        char* o = F(char*, p, 0);
        int k = 0;
        M90 = lbl_80407090;
        while (k <= 4) {
            unsigned M88 = lbl_80407088;
            acc = (acc & ~M88) | fn_80243944(t, (char*)out, o, L1, 0);
            if (acc & M90) goto early;
            if (!(acc & M88)) break;
            k++;
        }
    }
    M90 = lbl_80407090;
    for (;;) {
        // (p is 0 here)
        p = p ? F(char*, p, 0x14) : F(char*, L0, 0);
        if (!p) break;
        acc |= fn_802453C8(t, (char*)out, F(char*, p, 0), L0, p);
        if (acc & M90) goto early;
    }
    {
        char* nd = *out;
        if (F(int, nd, 0x14) != 0) {
            ret = (acc & lbl_8040708C) != 0;
        } else {
            if (nd) PoolDelete(nd);
            *out = 0;
            ret = 0;
        }
    }
    goto done;
early:
    ret = 2;
done:
    fn_8023DE2C(L5, 2);
    fn_8023DE2C(L4, 2);
    fn_8023DE2C(L3, 2);
    fn_8023DE2C(L2, 2);
    fn_8023DE2C(L1, 2);
    fn_8023DE2C(L0, 2);
    return ret;
}
