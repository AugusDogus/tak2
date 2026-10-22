#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3DB4(char* p) { F(int, p, 0x114) = 1; }
