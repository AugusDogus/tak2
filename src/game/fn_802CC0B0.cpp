#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC0B0(char* p, int x, int y) { F(int, p, 0x48c) = y; F(int, p, 0x490) = x; }
