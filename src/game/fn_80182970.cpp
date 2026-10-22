#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80182970(char* p) { F(int, p, 0x1a8) = 0; }
