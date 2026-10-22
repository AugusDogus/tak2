#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80259EC4(char* p, int v) { F(int, p, 0xc) = v; }
