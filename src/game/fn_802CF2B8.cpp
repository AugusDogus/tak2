#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CF2B8(char* p, float f) { F(float, p, 0xaac4) = f; }
