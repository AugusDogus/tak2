#include "port/types.h"
struct V {
    char pad[0x8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41(int, int, int, int, int, float, float, float, float, float, float, float, float);
};
// pass-through: the original leaves r4-r8 and f1-f8 untouched for the virtual call (no direct callers: a virtual/callback entry), so the
// caller's arguments reach the callee; the callee's arity is unknown here, so they are declared and forwarded (same code).
extern "C" void fn_800417CC(V* o, int pa4, int pa5, int pa6, int pa7, int pa8, float pf1, float pf2, float pf3, float pf4, float pf5, float pf6, float pf7, float pf8) { o->v41(pa4, pa5, pa6, pa7, pa8, pf1, pf2, pf3, pf4, pf5, pf6, pf7, pf8); }
