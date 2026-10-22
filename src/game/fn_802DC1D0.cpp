#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802DC1D0(char* p, int v) { F(int, p, 0x53c) = v; }
