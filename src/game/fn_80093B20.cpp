#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80093B20(char* p) { F(int, p, 0x77c) = 2; }
