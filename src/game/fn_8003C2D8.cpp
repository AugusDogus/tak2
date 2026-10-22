#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8003C2D8(char* p) { F(int, p, 0x4c) |= 0x40000; }
