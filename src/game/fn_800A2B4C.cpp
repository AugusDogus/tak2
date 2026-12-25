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
#include "port/types.h"
#include "game/vtab.h"
struct Chain;
struct Model;
extern "C" {
int fn_8018E650(char*, const char*, ...);   // sprintf
int fn_80190E70(const char*);            // strlen
void* fn_801BB8D8(int);                  // operator new
Chain* fn_8023E714(void* o);             // chain constructor
int fn_8023E828(Chain*, const char*);
int fn_802AF10C(void* tbl, S32* out, char* name);   // find a named node
}
struct Chain {
    char pad[0x34];
    VS2(a)
    virtual int Alloc(int n);
    virtual int Set(int i, int node);
    virtual int Finish(Model* model, void* nodes);
};
struct Model {
    char p0[0xc];
    GP(void) names;
    char nodes[1];
};
struct Actor {
    char p0[0x80];
    GP(Model) model;
    char p84[0x588 - 0x84];
    GP(Chain) chains[2];
};
extern "C" int fn_800A2D20(Actor*, int);
// Largest number of `digits` digits plus one, capped at INT_MAX.
static inline int Pow10(int digits)
{
    int v = 1;
    for (; digits > 0; digits--) {
        if (v > 0x7fffffff / 10) {
            v = 0x7fffffff;
            break;
        }
        v *= 10;
    }
    return v;
}
// Builds bone chain `idx` of the actor from the nodes "<name>1", "<name>2", ...: creates the chain object,
// binds the base name, counts the numbered nodes present in the model's node table (the number is capped by the
// digits that fit a 16-character name), allocates and fills the links and finishes against the model.
// Returns 1, 0 without memory, or the result of fn_800A2D20 (which drops the chain) on failure.
extern "C" int fn_800A2B4C(Actor* o, int idx, const char* name)
{
    o->chains[idx] = fn_8023E714(fn_801BB8D8(0x38));
    if (!o->chains[idx])
        return 0;
    if (!fn_8023E828(o->chains[idx], name))
        return fn_800A2D20(o, idx);
    int max = Pow10(16 - fn_80190E70(name));
    void* names = o->model->names;
    char buf[0x18];
    PORT_TEMP0(S32, node);
    int n;
    for (n = 1; n < max; n++) {
        fn_8018E650(buf, "%s%d", name, n);
        if (!fn_802AF10C(names, &node, buf))
            break;
    }
    if (!o->chains[idx]->Alloc(n))
        return fn_800A2D20(o, idx);
    for (int i = 1; i < n; i++) {
        fn_8018E650(buf, "%s%d", name, i);
        fn_802AF10C(names, &node, buf);
        if (!o->chains[idx]->Set(i, node))
            return fn_800A2D20(o, idx);
    }
    if (!o->chains[idx]->Finish(o->model, o->model->nodes))
        return fn_800A2D20(o, idx);
    return 1;
}
