#include "port/types.h"
struct Heap { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Check(int, S32*); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual int Mount(char*); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual int BlockSize(); virtual int Blocks(int, int); };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(Heap) lbl_804055C0;
void fn_800743A4(char*, int);
int fn_8007487C(char*, int);
}
// Find a card slot with room for a save: 0 = found, 4 = card full on the first slot, else the last error.
extern "C" int fn_800745F4(char* o)
{
    int tried = 0;
    char* cur = F(char*, o, 0x28);
    int r;
    int n;
    for (int i = 0; i <= 2; i++) {
        fn_800743A4(o, i);
        lbl_804055C0->Mount(F(char*, o, 0x28));
        n = fn_8007487C(o, i);
        int bs = lbl_804055C0->BlockSize();
        r = lbl_804055C0->Check(n * bs, &n);
        if (r == 4 && !tried) {
            F(char*, o, 0x28) = cur;
            return 4;
        }
        tried = 1;
        if (r == 0) {
            F(char*, o, 0x28) = cur;
            return 0;
        }
    }
    F(char*, o, 0x28) = cur;
    return r;
}
