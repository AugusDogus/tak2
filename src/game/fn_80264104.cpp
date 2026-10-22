#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80264104(char* p, int v) { F(int, p, 0xa8) = v; }
