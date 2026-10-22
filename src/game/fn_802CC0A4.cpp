#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC0A4(char* p, int x, int y) { F(int, p, 0x484) = y; F(int, p, 0x488) = x; }
