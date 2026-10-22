#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80183258(char* p) { F(int, p, 0x10) = 1; }
