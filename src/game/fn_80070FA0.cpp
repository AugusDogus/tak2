#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Heap { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual char* Alloc(int); virtual void Free(char*); };
extern "C" Heap* lbl_804055C0;
// Allocate the record buffer (header, 0x1e0 table, frames).
extern "C" void fn_80070FA0(char* o)
{
    char* b = lbl_804055C0->Alloc(0x1a5f0);
    F(char*, o, 0x30) = b + 0x10;
    F(char*, o, 0x40) = b;
    F(char*, o, 0x34) = b + 0x1f0;
}
