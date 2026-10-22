#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC08C(char* p, int x, int y) { F(int, p, 0x474) = y; F(int, p, 0x478) = x; }
