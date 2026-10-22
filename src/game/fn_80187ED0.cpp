#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80187ED0(char* p, int v) { F(int, p, 0xa4) = v; }
