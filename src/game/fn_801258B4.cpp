#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801258B4(char* p) { F(int, p, 0x10) |= 0x2; }
