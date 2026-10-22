#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8014BC38(char* p) { F(int, F(char*, p, 0xf0), 0x5bc) = 1; }
