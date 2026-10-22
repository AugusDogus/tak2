#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CF6D0(char* p, int v) { F(int, p, 0xaab8) = v; }
