#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Heap { char pad[0xc]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual char* Alloc(int); virtual void Free(char*); };
extern "C" Heap* lbl_804055C0;
// Release the record data and clear the playback fields.
extern "C" void fn_80071000(char* o)
{
    if (F(char*, o, 0x18)) {
        lbl_804055C0->Free(F(char*, o, 0x18));
        F(char*, o, 0x18) = 0;
    }
    if (F(int, o, 0x20)) F(int, o, 0x20) = 0;
    if (F(int, o, 0x1c)) F(int, o, 0x1c) = 0;
    F(int, o, 0x24) = 0;
}
