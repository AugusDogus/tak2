// ppcdiff-run: PPC_RET=fn_8023E714=0
// ppcdiff-run: PPC_RET=fn_8023E714=0x92000000,fn_8023E828=0
// ppcdiff-run: PPC_RET=fn_8023E714=0x92000000,fn_8023E828=1,fn_80190E70=14 PPC_RETSEQ=fn_802AF10C=1/1/0 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_8023E714=0x92000000,fn_8023E828=1,fn_80190E70=14 PPC_RETSEQ=fn_802AF10C=1/1/0 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_8023E714=0x92000000,fn_8023E828=1,fn_80190E70=14,fn_802AF10C=1 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_8023E714=0x92000000,fn_8023E828=1,fn_80190E70=15,fn_802AF10C=1 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_8023E714=0x92000000,fn_8023E828=1,fn_80190E70=16,fn_802AF10C=1 PPC_VRET=1
// ppcdiff-run: PPC_RET=fn_8023E714=0x92000000,fn_8023E828=1,fn_80190E70=3 PPC_RETSEQ=fn_802AF10C=1/1/1/1/0 PPC_VRET=1
// ppcdiff: vfill=0 vstk=0
// ppcdiff-plain: off the stubbed name lookup never fails at random (the count loop would run to its cap)
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803558BC[];              // "%s%d"-style format
int fn_800A2D20(char*, int);
int fn_8018E650(char*, const char*, ...);   // out a1=6   sprintf
int fn_80190E70(const char*);            // strlen
void* fn_801BB8D8(int);                  // new
struct Chain;
Chain* fn_8023E714(void* o);             // chain constructor
int fn_8023E828(void*, char*);
int fn_802AF10C(char* tbl, S32* out, char* name);   // out a2=1   find a named node
}
struct Chain {
    char pad[0x34];
    VS2(a)
    virtual S32 Alloc(S32 n);            // 2
    virtual S32 Set(S32 i, S32 node);    // 3
    virtual S32 Finish(char* model, char* nodes);   // 4
};
// Builds bone chain `idx` of the actor (o) from the nodes "<name>1", "<name>2", ...: creates the chain object
// (+0x588[idx]), binds the base name, counts the numbered nodes present in the model's node table (+0x80 -> +0xc;
// the number is capped by the digits that fit a 16-character name), allocates and fills the links and finishes
// against the model. Returns 1, 0 without memory, or the result of fn_800A2D20 (which drops the chain) on failure.
extern "C" int fn_800A2B4C(char* o, int idx, char* name)
{
    Chain* c = fn_8023E714(fn_801BB8D8(0x38));
    F(GP(Chain), o, 0x588 + idx * 4) = c;
    if (c == 0) return 0;
    if (fn_8023E828(c, name) != 0) {
        S32 k = 0x10 - fn_80190E70(name);
        S32 max = 1;
        while (k > 0) {
            max *= 10;
            k--;
            if (k <= 0) break;
            if (max > 0x0ccccccc) {
                max = 0x7fffffff;
                break;
            }
        }
        char* tbl = F(GP(char), F(GP(char), o, 0x80), 0xc);
        char buf[0x18];
        PORT_TEMP0(S32, node);
        S32 n = 1;
        while (n < max) {
            fn_8018E650(buf, lbl_803558BC, name, n);
            if (fn_802AF10C(tbl, &node, buf) == 0) break;
            n++;
        }
        if (F(GP(Chain), o, 0x588 + idx * 4)->Alloc(n) != 0) {
            S32 i;
            for (i = 1; i < n; i++) {
                fn_8018E650(buf, lbl_803558BC, name, i);
                fn_802AF10C(tbl, &node, buf);
                if (F(GP(Chain), o, 0x588 + idx * 4)->Set(i, node) == 0) break;
            }
            if (i >= n) {
                char* model = F(GP(char), o, 0x80);
                if (F(GP(Chain), o, 0x588 + idx * 4)->Finish(model, model + 0x10) != 0) return 1;
            }
        }
    }
    return fn_800A2D20(o, idx);
}
