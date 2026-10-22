#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80152A6C(char* p) { F(int, p, 0x6f0) = 1; }
