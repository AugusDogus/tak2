#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D8498(char* p) { F(int, p, 0x1d4) = 0; }
