#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" { extern TypeId lbl_803C5E5C[]; char* fn_802AB650(void*, void*); void fn_802AB564(void*, void*, int); }
extern "C" void fn_8000BBF0(void* a, void* b) {
    char* o = fn_802AB650(a, b);
    int r = 0;
    if (o && (F(unsigned, o, 0x0) & lbl_803C5E5C[0].mask) == lbl_803C5E5C[0].value) r = F(int, o, 0x5d4);
    fn_802AB564(a, b, r);
}
