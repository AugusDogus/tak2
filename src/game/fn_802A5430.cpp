#include "port/types.h"
struct Var { S32 id; char a[8]; F32 def; S32 type; };
struct Imp { S32 key; S32 b; };
struct Defs { char a[4]; S32 stack; S32 calls; char b[4]; S32 imports; U32 vars; char c[0xc]; GP(Imp) imp; GP(Var) var; };
struct Thread {
    U32 magic; char a; S8 b5; S8 b6; S8 b7; S8 n; S8 b9; U16 h0a; U32 vc; S32 v10; S32 v14; S32 v18; GP(Defs) q;
    GP(S32) impA; GP(S32) impB; GP(F32) var; GP(U8) varType; GP(U32) st; GP(U8) ty; GP(char) calls; S32 size; S32 v40; GP(char) save;
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
struct Stats { S32 threads, impA, impB, vars, stack, calls, total; };
struct Func { S32 key; S32 b; S32 a; };
struct FuncTable { S32 n; Func f[1]; };
extern "C" {
void* MemAlloc(int size, int align);
void* memset(void*, int, unsigned);
extern Stats lbl_803A92C4;
extern FuncTable gNativeTable;
}
static inline int Align4(int n) { return (n + 3) & ~3; }
extern "C" void fn_802A5430(O* o, int idx, Defs* src)
{
    int total = 0;
    int size;
    int offA = 0;
    int offVar = 0, offVarType = 0;
    int offSt = 0, offTy = 0;
    int offCalls = 0;
    Thread* t = (Thread*)MemAlloc(0x48, 8);
    memset(t, 0, 0x48);
    t->q = src;
    t->magic = 0xbeeffeed;
    o->s[idx] = t;
    t->b5 = 1;
    t->n = -1;
    t->b9 = -1;
    t->b6 = -1;
    t->b7 = -1;
    t->q->stack = 0x10;
    t->q->calls = 6;
    lbl_803A92C4.threads++;
    if (t->q->imports) {
        total = t->q->imports * 4;
        lbl_803A92C4.impA += total;
        offA = total;
        int sizeB = t->q->imports * 4;
        lbl_803A92C4.impB += sizeB;
        total += sizeB;
    }
    if (t->q->vars) {
        size = t->q->vars * 4;
        lbl_803A92C4.vars += size;
        offVar = total;
        total += size;
        offVarType = total;
        size = Align4(t->q->vars);
        lbl_803A92C4.vars += size;
        total += size;
    }
    if (t->q->stack) {
        size = t->q->stack * 4;
        lbl_803A92C4.stack += size;
        offSt = total;
        total += size;
        offTy = total;
        size = Align4(t->q->stack);
        lbl_803A92C4.stack += size;
        total += size;
    }
    if (t->q->calls) {
        size = t->q->calls * 4;
        lbl_803A92C4.calls += size;
        offCalls = total;
        total += size;
    }
    lbl_803A92C4.total += total;
    char* p = new char[total];
    memset(p, 0, total);
    t->size = total - offVar;
    t->save = p + offVar;
    if (t->q->imports) {
        t->impA = (S32*)p;
        t->impB = (S32*)(p + offA);
    } else {
        t->impA = 0;
        t->impB = 0;
    }
    if (t->q->vars) {
        t->var = (F32*)(p + offVar);
        t->varType = (U8*)(p + offVarType);
        for (unsigned i = 0; i < t->q->vars; i++) {
            if (t->q->var[i].type) {
                t->var[i] = t->q->var[i].def;
                t->varType[i] = t->q->var[i].type;
            }
        }
    } else {
        t->var = 0;
        t->varType = 0;
    }
    if (t->q->stack) {
        t->st = (U32*)(p + offSt);
        t->ty = (U8*)(p + offTy);
    } else {
        t->st = 0;
        t->ty = 0;
    }
    if (t->q->calls) t->calls = p + offCalls;
    else t->calls = 0;
    if (gNativeTable.n) {
        for (int i = 0; i < t->q->imports; i++) {
            int key = t->q->imp[i].key;
            for (int j = 0; j < gNativeTable.n; j++) {
                if (key == gNativeTable.f[j].key) {
                    t->impA[i] = gNativeTable.f[j].a;
                    t->impB[i] = gNativeTable.f[j].b;
                    break;
                }
            }
        }
    }
}
