#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802BE8CC(char* p, int v) { F(int, p, 0x10) = v; }
