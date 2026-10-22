#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80119770(char* p, int b) { F(int, p, 0x218) |= b; }
