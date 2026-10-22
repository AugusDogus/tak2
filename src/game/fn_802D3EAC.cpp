#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3EAC(char* p) { F(int, p, 0x118) = 1; }
