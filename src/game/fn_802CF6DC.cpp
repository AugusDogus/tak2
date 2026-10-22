#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CF6DC(char* p, float f) { F(float, p, 0xaac8) = f; }
