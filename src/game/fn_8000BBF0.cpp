#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" { extern TypeId kClass_Pickup[]; char* ts_PopInt(void*, void*); void ts_PushInt(void*, void*, int); }
extern "C" void Flea__GetCollisionPickupType(void* a, void* b) {
    char* o = ts_PopInt(a, b);
    int r = 0;
    if (o && (F(unsigned, o, 0x0) & kClass_Pickup[0].mask) == kClass_Pickup[0].value) r = F(int, o, 0x5d4);
    ts_PushInt(a, b, r);
}
