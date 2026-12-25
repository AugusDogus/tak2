#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803558BC[];              // "%s%d"-style node name format
int sprintf(char*, const char*, ...);   // out a1=4   sprintf
int strlen(const char*);            // strlen
int BoneChain__SetName(void*, char*);
int Skeleton__FindBoneByName(void* tbl, GP(char)* out, char* name);   // out a2=1
}
struct Chain {
    char pad[0x34];
    VS1(a)
    virtual int Fail();                          // 1
    virtual int Alloc(int n);                    // 2
    virtual int SetNode(int i, char* node);      // 3
    virtual int Attach(char* model, char* arg);  // 4
};
struct IkChain : Chain {
    F32 f38, f3c, f40, f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c, f70, f74, f78;
    char p7c[0xb0 - 0x7c];
    F32 fb0, fb4;
    U32 b31 : 1, b30 : 1, b29 : 1, rest : 29;
    F32 fbc;
    S32 fc0;
    void Scale(float a) { f38 = a * 1.2f; } void Set31(int v) { b31 = v; } void Set30(int v) { b30 = v; } void Set29(int v) { b29 = v; }
};
// Set up a bone chain (o) on a model from the numbered nodes "<name>1", "<name>2", ...: the nodes are counted
// (at most as many as the digits left in a 16-character name allow), storage is allocated, each node registered,
// the chain attached (arg defaults to model + 0x10) and the tuning reset to its defaults. Returns 1, or the result
// of the failure virtual when any step fails.
extern "C" int fn_800AEC94(IkChain* o, char* model, char* name, char* arg)
{
    char buf[0x18];
    PORT_TEMP0(GP(char), node);
    if (BoneChain__SetName(o, name) == 0) return o->Fail();
    S32 lim = 1;
    S32 k = 0x10 - strlen(name);
    if (k > 0) {
        for (;;) {
            lim *= 10;
            if (--k <= 0) break;
            if (lim > 0x0ccccccc) { lim = 0x7fffffff; break; }
        }
    }
    void* tbl = F(GP(void), model, 0xc);
    S32 n = 1;
    while (n < lim) {
        sprintf(buf, lbl_803558BC, name, n);
        if (Skeleton__FindBoneByName(tbl, &node, buf) == 0) break;
        n++;
    }
    if (o->Alloc(n) == 0) return o->Fail();
    for (S32 i = 1; i < n; i++) {
        sprintf(buf, lbl_803558BC, name, i);
        Skeleton__FindBoneByName(tbl, &node, buf);
        if (o->SetNode(i, node) == 0) return o->Fail();
    }
    if (arg == 0) arg = model + 0x10;
    if (o->Attach(model, arg) == 0) return o->Fail();
    o->Scale(3.0f); o->f3c = 0.25f; o->f40 = 0.6f; o->f48 = 300.0f; o->f4c = 0.94f; o->f50 = 0.1f; o->fbc = 0.0f; o->fc0 = 0; o->f68 = 0.0f; o->f64 = 0.0f; o->f70 = 0.0f; o->f6c = 0.0f; o->fb4 = 0.0f; o->fb0 = 0.0f; o->f74 = 0.0f; o->f78 = 0.0f; o->f54 = 0.0f; o->f60 = 0.0f; o->Set31(0); o->Set30(0); o->Set29(0); 
    return 1;
}
