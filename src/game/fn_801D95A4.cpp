#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void ts_PushFloat(void*, void*, float);
extern "C" void Simple__GetOBBYSize(char* a, void* b) { float f = F(float, F(char*, a, 0xc8), 0x398); ts_PushFloat(a, b, f + f); }
