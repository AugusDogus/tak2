#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3E30(char* p) { F(int, p, 0x114) = 0; }
