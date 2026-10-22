#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CF2AC(char* p, int v) { F(int, p, 0xaac0) = v; }
