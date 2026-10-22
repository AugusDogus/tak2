#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC0C8(char* p, int x, int y) { F(int, p, 0x49c) = y; F(int, p, 0x4a0) = x; }
