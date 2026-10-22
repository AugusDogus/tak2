#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CC074(char* p, int x, int y) { F(int, p, 0x464) = y; F(int, p, 0x468) = x; }
