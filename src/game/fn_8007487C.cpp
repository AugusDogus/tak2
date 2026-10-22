#include "port/types.h"
struct Heap { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Check(int, S32*); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual int Mount(char*); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual int BlockSize(); virtual int Blocks(int, int); };
extern "C" {
extern GP(Heap) lbl_804055C0;
int fn_80074358(void);
}
// Number of card blocks a save of this slot needs.
extern "C" int fn_8007487C(void* o, int slot)
{
    int n = fn_80074358();
    return lbl_804055C0->Blocks(slot, n);
}
