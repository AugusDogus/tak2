#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80181DD8(char* p, int v) { F(int, p, 0x5c) = v; }
