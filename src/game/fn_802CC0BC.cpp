#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC0BC(char* p, int x, int y) { F(int, p, 0x494) = y; F(int, p, 0x498) = x; }
