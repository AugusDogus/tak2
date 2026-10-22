#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_800DF4B4(char* p, int v) { F(int, p, 0x5e8) = v; }
