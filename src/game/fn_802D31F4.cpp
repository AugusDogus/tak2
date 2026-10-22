#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D31F4(char* p, int v) { F(int, p, 0x110) = v; }
