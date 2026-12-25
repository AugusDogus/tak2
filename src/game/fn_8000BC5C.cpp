#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80345A70[]; int ts_GetVarInt(void*, int, const char*); void fn_8000BCB8(S32*); void ts_SetVarInt(void*, int, const char*, int); }
extern "C" void fn_8000BC5C(char* p) {
    int v = ts_GetVarInt(F(void*, p, 0x80), 3, lbl_80345A70);
    fn_8000BCB8(&v);
    ts_SetVarInt(F(void*, p, 0x80), 3, lbl_80345A70, v);
}
