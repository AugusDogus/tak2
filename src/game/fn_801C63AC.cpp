#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C63AC(char* p) { F(int, F(char*, p, 0x28), 0x14) = 1; }
