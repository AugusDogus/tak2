#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8015E29C(char* p) { F(int, p, 0x16c) = 5; }
