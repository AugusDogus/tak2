#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8010AB70(char* p) { F(int, p, 0x120) = 1; }
