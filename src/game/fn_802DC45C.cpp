#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802DC45C(char* p, int v) { F(int, p, 0xab04) = v; }
