#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void LedgeGravity(char* p) { F(int, p, 0x10) |= 0x2; }
