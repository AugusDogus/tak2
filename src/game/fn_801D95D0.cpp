#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802AB5A4(void*, void*, float);
extern "C" void fn_801D95D0(char* a, void* b) { float f = F(float, F(char*, a, 0xc8), 0x39c); fn_802AB5A4(a, b, f + f); }
