#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036E6D0[];
void SceneMgr__DetachInstance(char*, int);
int fn_801BDA3C(char*);
void fn_8026F764(char*);
int MemFree(char*);
void BoneChainSet__Destroy(char*, int);
}
// Destructor: vtable, release the model (detach first when attached), the effect, free when asked.
extern "C" void fn_80084B78(char* o, int flags)
{
    F(char*, o, 0x50) = lbl_8036E6D0;
    if (F(char*, o, 0x30)) {
        if (F(int, F(char*, o, 0), 4)) {
            SceneMgr__DetachInstance(F(char*, o, 0x30), 0);
            fn_801BDA3C(F(char*, o, 0x30));
        }
        fn_8026F764(F(char*, o, 0x30));
        MemFree(F(char*, o, 0x30));
        F(char*, o, 0x30) = 0;
        if (F(char*, o, 0x34)) BoneChainSet__Destroy(F(char*, o, 0x34), 3);
    }
    if (flags & 1) delete o;
}
