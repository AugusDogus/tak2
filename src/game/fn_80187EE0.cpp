#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80187EE0(char* p, int v) { F(int, p, 0xac) = v; }
