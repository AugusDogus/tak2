#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80268844(char* p, int v) { F(int, p, 0x48) = v; }
