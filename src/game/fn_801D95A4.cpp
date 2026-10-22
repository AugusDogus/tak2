#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802AB5A4(void*, void*, float);
extern "C" void fn_801D95A4(char* a, void* b) { float f = F(float, F(char*, a, 0xc8), 0x398); fn_802AB5A4(a, b, f + f); }
