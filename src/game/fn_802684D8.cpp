#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802684D8(char* p, int v) { F(int, p, 0x8) = v; }
