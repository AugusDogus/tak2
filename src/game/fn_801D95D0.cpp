#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void ts_PushFloat(void*, void*, float);
extern "C" void Simple__GetOBBZSize(char* a, void* b) { float f = F(float, F(char*, a, 0xc8), 0x39c); ts_PushFloat(a, b, f + f); }
