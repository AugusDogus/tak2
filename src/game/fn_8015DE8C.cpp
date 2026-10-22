#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8015DE8C(char* p) { F(int, p, 0x180) = 1; }
