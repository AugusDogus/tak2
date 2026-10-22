#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Heap { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual char* Alloc(int); virtual void Free(char*); };
extern "C" {
extern GP(Heap) lbl_804055C0;
extern S32 lbl_803C64B8[];
int fn_80071190(void*, int);
void* memset(void*, int, unsigned long);
}
// Allocate the record data of `size` bytes and clear it.
extern "C" void fn_80071290(char* o, int size)
{
    fn_80071190(o, lbl_803C64B8[0]);
    F(char*, o, 0x18) = lbl_804055C0->Alloc(size);
    F(int, o, 0x1c) = F(int, o, 0x34);
    if (size) {
        F(int, F(char*, o, 0x20), 8) = size;
        memset(F(char*, o, 0x18), 0, size);
    }
}
