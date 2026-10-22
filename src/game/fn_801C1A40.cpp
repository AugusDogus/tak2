#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_801C1A40(char* p, int v) { F(int, p, 0x0) = v; }
