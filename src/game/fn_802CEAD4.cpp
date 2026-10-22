#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CEAD4(char* p, int v) { F(int, p, 0xaabc) = v; }
