#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC098(char* p, int x, int y) { F(int, p, 0x47c) = y; F(int, p, 0x480) = x; }
