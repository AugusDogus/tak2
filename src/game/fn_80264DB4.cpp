#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80264DB4(char* p, int v) { F(int, p, 0x0) = v; }
