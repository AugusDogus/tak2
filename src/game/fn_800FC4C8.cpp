#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800FC4C8(char* p, int b) { F(int, p, 0x14) |= b; }
