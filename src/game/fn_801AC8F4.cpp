#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801AC8F4(char* p) { F(int, p, 0x0) = 1; }
