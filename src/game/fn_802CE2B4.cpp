#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CE2B4(char* p, int v) { F(int, p, 0x14) = v; }
